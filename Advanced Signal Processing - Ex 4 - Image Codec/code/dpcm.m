function [dpcm_image] = dpcm(quantized_image)
    % Apply DPCM along the horizontal direction (4th dims in block format)
    dpcm_vector = diff(quantized_image(1, 1, :, :), 1, 4);
    
    % Initialize output as the original image
    dpcm_image = quantized_image;
    
    % Store the first DC value as is (there is no previous block for it)
    dpcm_image(1,1,:,1) = quantized_image(1,1,:,1);
    
    % Replace the remaining DC values with the computed DPCM differences
    dpcm_image(1,1,:,2:end) = dpcm_vector;
end

    


