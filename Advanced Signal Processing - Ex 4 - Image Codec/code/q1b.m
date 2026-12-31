clc, clear, close all

files = ["cat800x800.bmp", ...
        "flower800x800.bmp", ...
        "zakir800x800.bmp", ...
        "shades800x800.bmp"];

for imageName=files
    disp(" ___________ Image: " + imageName + " ___________");
    
    % Convert to grayscale and double precision
    BWimage = double(rgb2gray(imread(imageName)));
    % delta values given in the question 1.b
    deltas = [0.5, 0.25, 0.1, 0.05, 0.01, 0.005, 0.001];
    
    for delta=deltas
        encoded_bits = imageEncoder(BWimage,delta);
        bpp = calc_bpp(encoded_bits);
        restored_image = imageDecoder(encoded_bits,delta);
        psnr = calc_psnr(BWimage, restored_image);

        disp("delta = " +delta + ", psnr = " + psnr + " dB, bpp = " + bpp);
    end
    fprintf('\n');
end