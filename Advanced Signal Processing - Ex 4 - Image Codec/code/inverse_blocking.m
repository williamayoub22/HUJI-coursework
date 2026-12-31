function [reconstructedImage] = inverse_blocking(blocked_image)
    blockSize = 8;
    
    % Get the number of blocks in each dimension
    [~, ~, numBlocksX, numBlocksY] = size(blocked_image);
    
    % Compute the original image size
    numRows = numBlocksX * blockSize;
    numCols = numBlocksY * blockSize;
    
    % Initialize the reconstructed image
    reconstructedImage = zeros(numRows, numCols);
    
    % Loop through each block and place it back in the correct position
    for i = 1:numBlocksX
        for j = 1:numBlocksY
            % Extract the current 8x8 block
            block = blocked_image(:, :, i, j);
            
            %Place the block in its correct location in reconstructed image
            reconstructedImage((i-1)*blockSize+1:i*blockSize, ...
                               (j-1)*blockSize+1:j*blockSize) = block;
        end
    end
end