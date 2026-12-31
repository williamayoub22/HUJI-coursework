function [zigzag_image] = inverse_entropy(Encoder_Output_Bit_Stream)
    %% Constants
    numBlocksX = 100;
    numBlocksY = 100;
    numBlocks = numBlocksX * numBlocksY;
    lastNZ_bits_per_block = 6; % 6 bits for each lastNZ value
    
    %% Extract lastNZ_bit_stream and Gol_bitstream
    lastNZ_bit_stream_length = numBlocks * lastNZ_bits_per_block;
    lastNZ_bit_stream = ...
        Encoder_Output_Bit_Stream(end - lastNZ_bit_stream_length + 1:end);
    Gol_bitstream = ...
        Encoder_Output_Bit_Stream(1:end - lastNZ_bit_stream_length);
    
    %% Decode lastNZ_vec
    % The use of [] allows MATLAB to automatically determine the correct
    % number of columns (i.e., the number of blocks). +1 is added because
    % the entropy encoding step used: dec2bin(cur_last_NZ - 1, 6);
    lastNZ_vec = bin2dec( ...
        reshape(lastNZ_bit_stream, lastNZ_bits_per_block, [])') + 1;
    
    %% Initialize zigzag_image- assuming 64 coefficients per block
    zigzag_image = zeros(64, numBlocksX, numBlocksY); 
    
    %% Decode Gol_bitstream
    startindex = 1;
    for i = 1:numBlocksX
        for j = 1:numBlocksY
            linearIndex = (i - 1) * numBlocksY + j;
            current_lastNZ = lastNZ_vec(linearIndex);
            for symbol = 1:current_lastNZ
                [cursymbol, nextstartindex] = ...
                    golomb_dec(Gol_bitstream, startindex);
                zigzag_image(symbol, i, j) = cursymbol;
                startindex = nextstartindex;
            end
        end
    end
end