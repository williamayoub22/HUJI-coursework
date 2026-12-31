function bpp = calc_bpp(encoded_bits)
    % image dims
    rows = 800;
    cols = 800;
    % Multiply dimensions directly
    total_pixels = rows * cols; 
    % Calculate bits per pixel (BPP)
    bpp = length(encoded_bits) / total_pixels;
end
