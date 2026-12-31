function [dct_image] = dct(blocked_image)
    [blockSize, ~, numBlocksX, numBlocksY] = size(blocked_image);
    dct_image = zeros(blockSize, blockSize, numBlocksX, numBlocksY);
    
    % Loop over each block
    for i = 1:numBlocksX
        for j = 1:numBlocksY
            % Extract the current 8x8 block correctly
            block = squeeze(blocked_image(:, :, i, j));  
            
            % Store the result
            dct_image(:, :, i, j) = dct2(block);  
        end
    end
end
