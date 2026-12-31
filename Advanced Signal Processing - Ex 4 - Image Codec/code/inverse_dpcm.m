function [reconstructed_image] = inverse_dpcm(dpcm_image)
    % Initialize the output image with the same size as input
    reconstructed_image = dpcm_image;
    
    % Get the first DC value (which remains unchanged)
    reconstructed_image(1,1,:,1) = dpcm_image(1,1,:,1);
    
    % Reconstruct the DC values using cumulative sum
    reconstructed_image(1,1,:,2:end) = ...
        cumsum(dpcm_image(1,1,:,2:end), 4) + dpcm_image(1,1,:,1);
end
