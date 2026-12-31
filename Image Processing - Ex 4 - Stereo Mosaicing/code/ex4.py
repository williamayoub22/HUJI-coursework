"""
PANORAMA VIDEO GENERATION SYSTEM

Generates panoramic videos from sequential frames using Harris corner detection,
MOPS descriptors, and RANSAC-based rigid transformation estimation.
"""

import cv2
import numpy as np
import random
import math
import os
import glob
from PIL import Image
import time

# ==========================================
# CUSTOM KEYPOINT CLASS
# ==========================================
class KeyPoint:
    """Data container for feature attributes and descriptors."""
    def __init__(self, x, y, size):
        self.pt = (float(x), float(y))
        self.size = size
        self.angle = -1.0
        self.descriptor = None

    def __repr__(self):
        has_des = "Yes" if self.descriptor is not None else "No"
        return f"KeyPoint(pt={self.pt}, angle={self.angle:.2f}, desc={has_des})"

# ==========================================
# CONFIGURATION
# ==========================================
STRIP_WIDTH_RATIO = 0.15
MOTION_LIMIT_RATIO = 0.1
SAFE_MARGIN_RATIO = 0.15

MOPS_PATCH_SIZE = 40
MOPS_SAMPLE_STEP = 5
MOPS_BLUR_SIGMA = 1.0
MOPS_MATCHING_THRESHOLD = 0.5

HARRIS_BLOCK_SIZE = 2
HARRIS_K = 0.04
HARRIS_TARGET_POINT_COUNT = 1000
FIXED_FEATURE_SCALE = 1
HARRIS_THRESH=0.00001
MAX_FEATURES_FOR_RANSAC = 1000
FRAME_SKIP = 1
RANSAC_THRESHOLD = 0.2
RANSAC_CONFIDENCE = 0.99
MAX_RANSAC_ITERS = 300


# ==========================================
# FRAME LOADING & HARRIS
# ==========================================
def load_frames_from_directory(input_frames_path):
    """Loads all frame images from a directory in sorted order."""
    search_path = os.path.join(input_frames_path, "frame_*.jpg")
    frame_files = sorted(glob.glob(search_path))
    frames = []
    print(f"Loading frames from: {input_frames_path}")
    for fpath in frame_files:
        img = cv2.imread(fpath)
        if img is not None: frames.append(img)
    return frames

def compute_image_gradients(gray):
    """Computes horizontal and vertical image gradients using simple kernels."""
    kernel_x = np.array([[1, 0, -1]], dtype=np.float32)
    kernel_y = np.array([[1], [0], [-1]], dtype=np.float32)
    return cv2.filter2D(gray, cv2.CV_32F, kernel_x), cv2.filter2D(gray, cv2.CV_32F, kernel_y)

KERNEL = np.ones((HARRIS_BLOCK_SIZE, HARRIS_BLOCK_SIZE), dtype=np.float32)
def compute_harris_response(Ix, Iy):
    """Computes the Harris corner response matrix from image gradients."""
    Ix2, Iy2, Ixy = Ix ** 2, Iy ** 2, Ix * Iy
    Sxx = cv2.filter2D(Ix2, cv2.CV_32F, KERNEL)
    Syy = cv2.filter2D(Iy2, cv2.CV_32F, KERNEL)
    Sxy = cv2.filter2D(Ixy, cv2.CV_32F, KERNEL)
    det = (Sxx * Syy) - (Sxy ** 2)
    trace = Sxx + Syy
    return det - (HARRIS_K * (trace ** 2))

def select_top_corners(R, target_count):
    """Selects the top corner keypoints based on Harris response values."""
    R_flat = R.ravel()
    K = min(len(R_flat), target_count)
    thresh = max(np.partition(R_flat, -K)[-K], HARRIS_THRESH) if K > 0 else 0.0
    y_coords, x_coords = np.where(R >= thresh)
    return [KeyPoint(float(x), float(y), size=FIXED_FEATURE_SCALE) for x, y in zip(x_coords, y_coords)]

def harris_detect_points(img_bgr):
    """Detects Harris corners in an image and returns keypoints and grayscale image."""
    gray = cv2.cvtColor(img_bgr, cv2.COLOR_BGR2GRAY)
    gray = np.float32(gray) / 255.0
    Ix, Iy = compute_image_gradients(gray)
    R = compute_harris_response(Ix, Iy)
    return select_top_corners(R, HARRIS_TARGET_POINT_COUNT), gray

# ==========================================
# MOPS DESCRIPTORS
# ==========================================
def get_patch_orientation(img_gray, x, y):
    """Computes the dominant gradient orientation at a keypoint location."""
    h, w = img_gray.shape
    if x <= 0 or x >= w - 1 or y <= 0 or y >= h - 1: return 0.0
    dx = img_gray[int(y), int(x) + 1] - img_gray[int(y), int(x) - 1]
    dy = img_gray[int(y) + 1, int(x)] - img_gray[int(y) - 1, int(x)]
    return np.degrees(np.arctan2(dy, dx))

def extract_rotated_patch(gray, x, y, angle, patch_size):
    """Extracts a rotation-normalized patch centered at the keypoint."""
    half = patch_size // 2
    M = cv2.getRotationMatrix2D((x, y), angle, 1.0)
    M[0, 2] += (half - x)
    M[1, 2] += (half - y)
    return cv2.warpAffine(gray, M, (patch_size, patch_size), flags=cv2.INTER_LINEAR)

def normalize_descriptor(patch, sample_step):
    """Subsamples and normalizes a patch to create a descriptor vector."""
    sub = patch[::sample_step, ::sample_step]
    expected_size = patch.shape[0] // sample_step
    if sub.shape != (expected_size, expected_size): return None
    mu, sigma = np.mean(sub), np.std(sub)
    if sigma < 1e-6: return np.zeros(sub.size, dtype=np.float32)
    return ((sub - mu) / sigma).flatten()

def compute_mops_descriptors(img_bgr, keypoints):
    """Computes MOPS descriptors and stores them inside each keypoint object."""
    gray = cv2.cvtColor(img_bgr, cv2.COLOR_BGR2GRAY)
    gray = np.float32(gray) / 255.0
    valid_keypoints = []

    for kp in keypoints:
        x, y = kp.pt
        ang = get_patch_orientation(gray, x, y)
        kp.angle = ang

        patch = extract_rotated_patch(gray, x, y, ang, MOPS_PATCH_SIZE)
        if MOPS_BLUR_SIGMA > 0:
            patch = cv2.GaussianBlur(patch, (0, 0), MOPS_BLUR_SIGMA, MOPS_BLUR_SIGMA)

        desc = normalize_descriptor(patch, MOPS_SAMPLE_STEP)
        if desc is not None:
            kp.descriptor = desc
            valid_keypoints.append(kp)

    return valid_keypoints

# ==========================================
# MATCHING
# ==========================================
def match_features_with_ratio_test(des1, des2, ratio=MOPS_MATCHING_THRESHOLD):
    """Matches descriptors using BFMatcher with Lowe's ratio test."""
    matches = cv2.BFMatcher(cv2.NORM_L2).knnMatch(des1, des2, k=2)
    good_matches = []
    for m, n in matches:
        if m.distance < ratio * n.distance:
            good_matches.append(m)
    return good_matches

def filter_matches_by_displacement(matches, kp1, kp2, max_dx, max_dy):
    """Filters matches based on maximum allowed displacement in x and y."""
    valid_matches = []
    for m in matches:
        pt_src = kp2[m.trainIdx].pt
        pt_dst = kp1[m.queryIdx].pt
        if abs(pt_src[0] - pt_dst[0]) < max_dx and abs(pt_src[1] - pt_dst[1]) < max_dy:
            valid_matches.append(m)
    return valid_matches

def extract_matched_points(matches, kp1, kp2):
    """Extracts source and destination point arrays from matches."""
    src = np.float32([kp2[m.trainIdx].pt for m in matches])
    dst = np.float32([kp1[m.queryIdx].pt for m in matches])
    return src, dst


# ==========================================
# RANSAC
# ==========================================
def calculate_manual_rigid_transformation(xy, xy_prime):
    """Computes a 3x3 rigid transformation matrix from two point correspondences."""
    vec_xy = xy[1] - xy[0]
    vec_xy_prime = xy_prime[1] - xy_prime[0]

    theta = np.arctan2(vec_xy_prime[1], vec_xy_prime[0]) - np.arctan2(vec_xy[1], vec_xy[0])

    cos_theta = np.cos(theta)
    sin_theta = np.sin(theta)

    R = np.array([
        [cos_theta, -sin_theta],
        [sin_theta, cos_theta]
    ])

    t_vector = xy_prime[0] - (xy[0] @ R)
    tx = t_vector[0]
    ty = t_vector[1]

    M = np.array([
        [cos_theta, -sin_theta, tx],
        [sin_theta, cos_theta, ty],
        [0, 0, 1]
    ])

    return M

def count_inliers(M, src_h, pts_dst, thresh_sq):
    """Counts the number of inliers given a transformation and threshold."""
    proj = (M @ src_h.T).T
    err = np.sum((proj[:, :2] - pts_dst) ** 2, axis=1)
    return np.sum(err < thresh_sq)

def update_max_iterations(inlier_ratio, confidence, current_max):
    """Adaptively updates the maximum RANSAC iterations based on inlier ratio."""
    if not (0 < inlier_ratio < 1.0): return current_max
    try:
        num = math.log(1 - confidence)
        denom = math.log(1 - inlier_ratio ** 2)
        if abs(denom) > 1e-10: return min(max(int(num / denom), 2), MAX_RANSAC_ITERS)
    except: pass
    return current_max

def manual_ransac_rigid_optimized(pts_src, pts_dst, confidence):
    """Performs RANSAC to estimate the best rigid transformation."""
    count = len(pts_src)
    if count < 2: return None
    max_inliers, best_M = 0, None
    thresh_sq = RANSAC_THRESHOLD ** 2
    src_h = np.hstack((pts_src, np.ones((count, 1))))
    iters, max_iters = 0, MAX_RANSAC_ITERS
    while iters < max_iters:
        idx = random.sample(range(count), 2)
        M = calculate_manual_rigid_transformation(pts_src[idx], pts_dst[idx])
        inliers = count_inliers(M, src_h, pts_dst, thresh_sq)
        if inliers > max_inliers:
            max_inliers, best_M = inliers, M
            max_iters = update_max_iterations(inliers / count, confidence, max_iters)
        iters += 1
    return best_M


# ==========================================
# REGISTRATION
# ==========================================
def detect_and_describe_features(img):
    """Detects Harris corners and computes MOPS descriptors for an image."""
    kp, _ = harris_detect_points(img)
    kp_valid = compute_mops_descriptors(img, kp)
    return kp_valid

def match_and_estimate_from_features(kp1, kp2, max_dx, max_dy):
    """Matches features between two keypoint sets and estimates transformation."""
    if len(kp1) < 2 or len(kp2) < 2:
        return None

    des1 = np.array([k.descriptor for k in kp1])
    des2 = np.array([k.descriptor for k in kp2])

    matches = match_features_with_ratio_test(des1, des2)

    if len(matches) < 2:
        return None

    matches = sorted(matches, key=lambda x: x.distance)[:MAX_FEATURES_FOR_RANSAC]
    src, dst = extract_matched_points(matches, kp1, kp2)

    return manual_ransac_rigid_optimized(src, dst, RANSAC_CONFIDENCE)

def compute_cumulative_transforms(frames, h_src, w_src):
    """Computes cumulative transformations for all frames relative to the first."""
    max_dx = w_src * MOTION_LIMIT_RATIO
    max_dy = h_src * MOTION_LIMIT_RATIO
    H_global = np.eye(3)
    H_list = [H_global]

    prev_kp = detect_and_describe_features(frames[0])

    for i in range(FRAME_SKIP, len(frames), FRAME_SKIP):
        curr_kp = detect_and_describe_features(frames[i])

        M = match_and_estimate_from_features(prev_kp, curr_kp, max_dx, max_dy)

        if M is not None:
            H_global = H_global @ M

        H_list.extend([H_global] * FRAME_SKIP)
        prev_kp = curr_kp

    return H_list



# ==========================================
# CANVAS & STITCHING
# ==========================================

def manual_perspective_transform(points, H):
    """Applies a homography transformation to a set of 2D points."""
    original_shape = points.shape
    pts_flat = points.reshape(-1, 2)
    num_points = pts_flat.shape[0]

    ones = np.ones((num_points, 1))
    pts_homogeneous = np.hstack([pts_flat, ones])

    transformed_h = H @ pts_homogeneous.T

    w = transformed_h[2, :]

    x_prime = transformed_h[0, :] / w
    y_prime = transformed_h[1, :] / w

    transformed_pts = np.vstack([x_prime, y_prime]).T

    return transformed_pts.reshape(original_shape)


def compute_transformed_corners(H_list, h_src, w_src, num_frames):
    """Computes transformed corner positions for all frames."""
    corners = np.float32([[0, 0], [0, h_src], [w_src, h_src], [w_src, 0]]).reshape(-1, 1, 2)
    num_transforms = min(num_frames, len(H_list))

    all_corners = np.concatenate([manual_perspective_transform(corners, H) for H in H_list[:num_transforms]], axis=0)

    return all_corners

def compute_canvas_dimensions(all_corners):
    """Computes the output canvas size and shift transformation."""
    [xmin, ymin] = all_corners.min(axis=0).ravel() - 0.5
    [xmax, ymax] = all_corners.max(axis=0).ravel() + 0.5
    global_width = int(xmax - xmin)
    global_height = int(ymax - ymin)
    T_shift = np.array([[1, 0, -xmin], [0, 1, -ymin], [0, 0, 1]])
    return global_width, global_height, T_shift

def compute_strip_positions(w_src, n_out_frames):
    """Computes the horizontal strip positions for each output frame."""
    strip_w_px = int(w_src * STRIP_WIDTH_RATIO)
    safe_margin_px = int(w_src * SAFE_MARGIN_RATIO)
    start_x_right = (w_src - safe_margin_px) - strip_w_px
    start_x_left = safe_margin_px
    if start_x_right < start_x_left: start_x_right = start_x_left = (w_src - strip_w_px) / 2
    return np.linspace(start_x_right, start_x_left, n_out_frames), strip_w_px

def create_strip_mask(h_src, w_src, x_start, strip_width):
    """Creates a binary mask for extracting a vertical strip from a frame."""
    mask = np.zeros((h_src, w_src), dtype=np.uint8)
    x_end = int(x_start + strip_width)
    mask[:, int(x_start):x_end] = 255
    return mask

def initialize_strip_tasks(h_src, w_src, global_height, global_width, x_starts, strip_w_px):
    """Initializes strip task structures with canvases and masks."""
    strip_tasks = []
    for xs in x_starts:
        mask_src = create_strip_mask(h_src, w_src, xs, strip_w_px)
        canvas = np.zeros((global_height, global_width, 3), dtype=np.uint8)
        strip_tasks.append({'canvas': canvas, 'mask_src': mask_src})
    return strip_tasks

def warp_frame_to_canvas(frame, M_final, global_width, global_height):
    """Warps a frame onto the global canvas using an affine transformation."""
    return cv2.warpAffine(frame, M_final[:2], (global_width, global_height), flags=cv2.INTER_LINEAR)

def apply_strip_to_canvas(canvas, warped_frame, mask_src, M_final, global_width, global_height):
    """Applies a masked strip from the warped frame to the canvas."""
    warped_mask = cv2.warpAffine(mask_src, M_final[:2], (global_width, global_height), flags=cv2.INTER_LINEAR)
    if np.count_nonzero(warped_mask) > 0:
        locs = warped_mask > 0
        canvas[locs] = warped_frame[locs]

def stitch_all_frames(frames, H_list, T_shift, strip_tasks, global_width, global_height):
    """Stitches all frames onto their respective strip canvases."""
    print("Stitching strips...")
    for i, frame in enumerate(frames):
        if i >= len(H_list): break
        M_final = T_shift @ H_list[i]
        warped_frame = warp_frame_to_canvas(frame, M_final, global_width, global_height)
        for task in strip_tasks:
            apply_strip_to_canvas(task['canvas'], warped_frame, task['mask_src'], M_final, global_width, global_height)

def convert_canvases_to_pil(strip_tasks):
    """Converts canvas arrays to PIL Image objects."""
    pil_output_list = []
    for task in strip_tasks:
        rgb_canvas = cv2.cvtColor(task['canvas'], cv2.COLOR_BGR2RGB)
        pil_output_list.append(Image.fromarray(rgb_canvas))
    return pil_output_list

def generate_panorama(input_frames_path, n_out_frames):
    """Main function that generates panoramic frames from input images."""
    frames = load_frames_from_directory(input_frames_path)
    if len(frames) < 2: return []
    print(f"Loaded {len(frames)} frames. Processing...")
    h_src, w_src = frames[0].shape[:2]

    H_list = compute_cumulative_transforms(frames, h_src, w_src)
    all_corners = compute_transformed_corners(H_list, h_src, w_src, len(frames))
    global_width, global_height, T_shift = compute_canvas_dimensions(all_corners)
    x_starts, strip_w_px = compute_strip_positions(w_src, n_out_frames)
    strip_tasks = initialize_strip_tasks(h_src, w_src, global_height, global_width, x_starts, strip_w_px)
    stitch_all_frames(frames, H_list, T_shift, strip_tasks, global_width, global_height)
    return convert_canvases_to_pil(strip_tasks)

# ==========================================
# MAIN
# ==========================================
def save_video_from_frames(frames_list, output_path, fps=10):
    """Saves a list of PIL frames as an MP4 video file."""
    if not frames_list: return
    first_frame = np.array(frames_list[0])
    height, width, _ = first_frame.shape
    fourcc = cv2.VideoWriter_fourcc(*'mp4v')
    out = cv2.VideoWriter(output_path, fourcc, fps, (width, height))
    print(f"Writing video to {output_path}...")
    for pil_img in frames_list:
        rgb_frame = np.array(pil_img)
        bgr_frame = cv2.cvtColor(rgb_frame, cv2.COLOR_RGB2BGR)
        out.write(bgr_frame)
    out.release()
    print("Video generation complete.")

# if __name__ == "__main__":
#     INPUT_DIR = "./inputs/frames/m7"
#     OUTPUT_VIDEO_PATH = "./outputs/bad_result.mp4"
#     NUM_OUTPUT_FRAMES = 20
#     start_time = time.perf_counter()
#     generated_frames = generate_panorama(INPUT_DIR, NUM_OUTPUT_FRAMES)
#     end_time = time.perf_counter()
#     print(f"--- Finished in {end_time - start_time:.3f} seconds ---")
#     save_video_from_frames(generated_frames, OUTPUT_VIDEO_PATH, fps=10)
#
#
#     INPUT_DIR = "./inputs/frames/m2"
#     OUTPUT_VIDEO_PATH = "./outputs/good_result.mp4"
#     NUM_OUTPUT_FRAMES = 20
#     start_time = time.perf_counter()
#     generated_frames = generate_panorama(INPUT_DIR, NUM_OUTPUT_FRAMES)
#     end_time = time.perf_counter()
#     print(f"--- Finished in {end_time - start_time:.3f} seconds ---")
#     save_video_from_frames(generated_frames, OUTPUT_VIDEO_PATH, fps=10)
#
#
#     INPUT_DIR = "./inputs/frames/kes"
#     OUTPUT_VIDEO_PATH = "./outputs/viewpoint_result.mp4"
#     NUM_OUTPUT_FRAMES = 20
#     start_time = time.perf_counter()
#     generated_frames = generate_panorama(INPUT_DIR, NUM_OUTPUT_FRAMES)
#     end_time = time.perf_counter()
#     print(f"--- Finished in {end_time - start_time:.3f} seconds ---")
#     save_video_from_frames(generated_frames, OUTPUT_VIDEO_PATH, fps=10)