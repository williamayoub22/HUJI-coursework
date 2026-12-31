function [zizag_image] = zigzag(quantized_image)
    %% vectorize the blocks and create a 64x100x100 image
    [blockSize, ~, numBlocksX, numBlocksY] = size(quantized_image);
    zizag_image = zeros(blockSize * blockSize, numBlocksX, numBlocksY);
    
    % Loop over each block
    for i = 1:numBlocksX
        for j = 1:numBlocksY
            % Extract the current 8x8 block correctly
            quantized_block = squeeze(quantized_image(:, :, i, j));  
            zigzag_block = quantized_block(:);
            % Store the result
            zizag_image(:, i, j) = zigzag_block;  
        end
    end
    
    %% zigzag order
    ZigZagOrd = load("ZigZagOrd").ZigZagOrd;
    zizag_image = zizag_image(ZigZagOrd,:,:);
end