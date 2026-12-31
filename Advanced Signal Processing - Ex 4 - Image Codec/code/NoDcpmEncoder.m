function [outputBitStream] = NoDcpmEncoder(image, delta)
    %% flags
    use_dpcm = 0; % toggle the use of dpcm
    
    %% the steps decibed in class. each has its own function with doc.
    BWimage = image;
    scaledImage = scaling(BWimage); 
    blocked_image = blocking(scaledImage);
    dct_image = dct(blocked_image);
    quantized_image = quantize(dct_image,delta);
    if use_dpcm==1
        updated_quantized_image = dpcm(quantized_image);
    else
        updated_quantized_image = quantized_image;
    end
    zigzag_image = zigzag(updated_quantized_image);
    entropy_ouput = entropy(zigzag_image);
    outputBitStream = entropy_ouput;
end