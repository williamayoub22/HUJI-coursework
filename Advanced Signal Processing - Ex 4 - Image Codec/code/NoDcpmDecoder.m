function [decodedImage] = NoDcpmDecoder(inputBitStream, delta)
    %% flags
    use_dpcm = 0;
    
    %% the steps decibed in class. each has its own function with doc.
    entropy_ouput = inputBitStream;
    inverse_entropy_output = inverse_entropy(entropy_ouput);
    unzigzaged_image = inverse_zigzag(inverse_entropy_output);
    unquantizaized_image = inverse_quantize(unzigzaged_image,delta);
    if use_dpcm==1
        removed_dcpm_image = inverse_dpcm(unquantizaized_image); 
    else
        removed_dcpm_image = unquantizaized_image;
    end
    idct_image = inverse_dct(removed_dcpm_image);
    unblocked_image = inverse_blocking(idct_image);
    unscaled_image = inverse_scaling(unblocked_image);
    decodedImage = unscaled_image;
end

