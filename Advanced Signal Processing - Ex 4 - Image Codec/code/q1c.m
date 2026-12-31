clc, clear, close all

% images to load
files = ["cat800x800.bmp", ...
        "flower800x800.bmp", ...
        "zakir800x800.bmp", ...
        "shades800x800.bmp"];

for imageName=files
    % Convert to grayscale and double precision
    BWimage = double(rgb2gray(imread(imageName)));
    % delta values given in the question 1.b
    delta=0.5;
    encoded_bits = imageEncoder(BWimage,delta);
    restored_image = imageDecoder(encoded_bits,delta);

    %plot
    figure;
    subplot(1,2,1); 
    imshow(uint8(BWimage)); 
    title("Original Image");
    subplot(1,2,2); 
    imshow(uint8(restored_image)); 
    title("Reconstructed Image, delta = " + delta);  
end