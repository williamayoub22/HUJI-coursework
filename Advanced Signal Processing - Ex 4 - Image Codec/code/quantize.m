function [quantized_image] = quantize(dct_image,delta)
    [blockSize, ~, numBlocksX, numBlocksY] = size(dct_image);
    quantized_image = zeros(blockSize, blockSize, numBlocksX, numBlocksY);
    
    % Loop over each block
    for i = 1:numBlocksX
        for j = 1:numBlocksY
            % Extract the current 8x8 block correctly
            dct_block = squeeze(dct_image(:, :, i, j));  
            
            % Store the result
            quantized_image(:, :, i, j) = round(dct_block/delta);  
        end
    end
end