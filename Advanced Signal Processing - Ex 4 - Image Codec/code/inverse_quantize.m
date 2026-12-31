function [unquantized_image] = inverse_quantize(quantized_image,delta)

    [blockSize, ~, numBlocksX, numBlocksY] = size(quantized_image);
    unquantized_image = zeros(blockSize, blockSize, numBlocksX, numBlocksY);
    
    % Loop over each block
    for i = 1:numBlocksX
        for j = 1:numBlocksY
            % Extract the current 8x8 block correctly
            quantized_block = squeeze(quantized_image(:, :, i, j));  
            
            % Store the result
            unquantized_image(:, :, i, j) = quantized_block * delta;  
        end
    end
end