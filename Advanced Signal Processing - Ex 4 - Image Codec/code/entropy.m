function [Encoder_Output_Bit_Stream] = entropy(zigzag_image)
    %% Input dimensions
    [ ~ , numBlocksX, numBlocksY] = size(zigzag_image);
    
    %% Output variables
    lastNZ_bit_stream = []; % init empty bits for concentration
    Gol_bitstream = [];

    %% Compute Golomb bitstream and lastNZ bit stream
    for i = 1:numBlocksX
        for j = 1:numBlocksY
            % Extract the zigzag vector
            zigzag_vector = zigzag_image(:, i, j);
            cur_last_NZ = find(zigzag_vector,1,'last');
            
            if isempty(cur_last_NZ)
                cur_last_NZ = 1;
            end
            
            bitsoflastNZ = dec2bin(cur_last_NZ-1,6);
            lastNZ_bit_stream = [lastNZ_bit_stream, bitsoflastNZ];
            
            % Compute Golomb encoding for nonzero coefficients
            cur_Gol_bitstream = golomb_enc(zigzag_vector(1:cur_last_NZ));
            % Direct concatenation
            Gol_bitstream = [Gol_bitstream, cur_Gol_bitstream]; 
            
        end
    end

    %% Final Output
    Encoder_Output_Bit_Stream = [Gol_bitstream, lastNZ_bit_stream];
end

