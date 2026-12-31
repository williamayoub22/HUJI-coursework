function [scaledImage] = scaling(image)
    scaledImage = (image - 128) / 256;
end