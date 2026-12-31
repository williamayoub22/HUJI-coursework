function [blocked_image] = blocking(scaledImage)
    blockSize = 8;
    [numRows, numCols] = size(scaledImage);
    
    % Calculate the number of blocks
    numBlocksX = numRows / blockSize;
    numBlocksY = numCols / blockSize;
    
    % Initialize the blocked image as a 4D array
    blocked_image = zeros(blockSize,blockSize,numBlocksX, numBlocksY);
    
    % Loop through the image and extract 8x8 blocks
    for i = 1:numBlocksX
        for j = 1:numBlocksY
            % Extract the current 8x8 block from the image
            block = scaledImage((i-1)*blockSize+1:i*blockSize, ...
                                (j-1)*blockSize+1:j*blockSize);
            
            % Store the block in the blocked image
            blocked_image(:, :,i, j) = block;
        end
    end
end