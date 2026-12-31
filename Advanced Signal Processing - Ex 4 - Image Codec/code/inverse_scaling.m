function [unscaledImage] = inverse_scaling(scaledImage)
    unscaledImage = (scaledImage * 256) + 128;
end

