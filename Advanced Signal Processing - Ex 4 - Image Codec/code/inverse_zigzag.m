function [inverse_zigzag_image] = inverse_zigzag(zigzag_image)
    %% inverse the zigzag order
    ZigZagOrdInv = load("ZigZagOrd").ZigZagOrdInv;
    zigzag_image = zigzag_image(ZigZagOrdInv,:,:);
    
    %% Reconstruct (reshape) each block from 64 into 8x8
    [blockSize_squared, numBlocksX, numBlocksY] = size(zigzag_image);
    blockSize = sqrt(blockSize_squared);
    inverse_zigzag_image = ...
        zeros(blockSize, blockSize, numBlocksX, numBlocksY);
    for i = 1:numBlocksX
        for j = 1:numBlocksY
            % Extract the zigzag vector
            zigzag_vector = zigzag_image(:, i, j);
            % Reshape 64 -> 8x8 block
            recontructed_block = ...
                reshape(zigzag_vector, blockSize, blockSize);
            % put into the matrix
            inverse_zigzag_image(:, :, i, j) = recontructed_block;
        end
    end
end
