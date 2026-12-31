function [idct_image] = inverse_dct(dct_image)
    [blockSize, ~, numBlocksX, numBlocksY] = size(dct_image);
    idct_image = zeros(blockSize, blockSize, numBlocksX, numBlocksY);
    
    % Loop over each block
    for i = 1:numBlocksX
        for j = 1:numBlocksY
            % Extract the current 8x8 block correctly
            dct_block = squeeze(dct_image(:, :, i, j));  
            
            % Store the result
            idct_image(:, :, i, j) = idct2(dct_block);
        end
    end
end

