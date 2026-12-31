function psnr_value = calc_psnr(original_image, reconstructed_image)
    % Convert images to double for precision in calculations
    original_image = double(original_image);
    reconstructed_image = double(reconstructed_image);

    % Calculate Mean Squared Error (MSE)
    mse = mean((original_image - reconstructed_image).^2, 'all');
    %{
    % Avoid division by zero (if images are identical)
    if mse == 0
        psnr_value = Inf;  % Infinite PSNR for a perfect reconstruction
        return;
    end
    %}
    
    % Compute PSNR using the peak value of 255 (for 8-bit images)
    max_pixel_value = 255;
    psnr_value = 10 * log10(max_pixel_value / sqrt(mse));
end
