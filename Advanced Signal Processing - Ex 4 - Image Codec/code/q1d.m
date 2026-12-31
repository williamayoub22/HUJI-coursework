clc,clear,close all

%% loading file data
% cat
catPSNR = load("JPEGbenchmark").catPSNRvecJpeg;
catSize = load("JPEGbenchmark").catSizevecJpeg;
% flower
flowerPSNR = load("JPEGbenchmark").flowerPSNRvecJpeg;
flowerSize = load("JPEGbenchmark").flowerSizevecJpeg;
%zakir benchmarks
zakirPSNR  = load("JPEGbenchmark").zakirPSNRvecJpeg;
zakirSize  = load("JPEGbenchmark").zakirSizevecJpeg;
%shades benchmarks
shadesPSNR = load("JPEGbenchmark").shadesPSNRvecJpeg;
shadesSize = load("JPEGbenchmark").shadesSizevecJpeg;

%% setting up the data for multiple files
files = ["cat800x800.bmp", ...
        "flower800x800.bmp", ...
        "zakir800x800.bmp", ...
        "shades800x800.bmp"];
given_psnr = [catPSNR; flowerPSNR; zakirPSNR; shadesPSNR];
given_bpp = [catSize; flowerSize; zakirSize; shadesSize];
deltas = [0.5, 0.25, 0.1, 0.05, 0.01, 0.005, 0.001];

%% iterate over the files and calc 
for i=1:length(files)
    %% extract file's data
    imageName = files(i);
    benchmarkSizevecJpeg = given_bpp(i,:);
    benchmarkPSNRvecJpeg = given_psnr(i,:);
    %% _______________  plots _______________
    %% matlab benchmarks - part 1 of the question
    figure;
    hold on;
    plot(benchmarkSizevecJpeg,benchmarkPSNRvecJpeg, 'o-');
    %% input 
    BWimage = double(rgb2gray(imread(imageName)));
    
    %% our algorithim with dcpm - part 2 of the question
    counter = 1;
    bpp = zeros(1, length(deltas));
    psnr = zeros(1, length(deltas));
    for delta=deltas
        encoded_bits = imageEncoder(BWimage,delta);
        bpp(counter) = calc_bpp(encoded_bits);
        restored_image = imageDecoder(encoded_bits,delta);
        psnr(counter) = calc_psnr(BWimage, restored_image);   
        counter = counter + 1; 
    end
    plot(bpp, psnr, 'o-');

    %% our algorithim without dcpm - part 3 of the question
    counter=1;
    bpp_no_dcpm=zeros(1,length(deltas));
    psnr_no_dcpm=zeros(1,length(deltas));
    for delta=deltas
        encoded_bits = NoDcpmEncoder(BWimage,delta);
        bpp_no_dcpm(counter) = calc_bpp(encoded_bits);
        restored_image = NoDcpmDecoder(encoded_bits,delta);
        psnr_no_dcpm(counter) = calc_psnr(BWimage, restored_image);  
        counter = counter+1; 
    end
    plot(bpp_no_dcpm, psnr_no_dcpm, 'o-');


    title("SNR vs. bits-per-pixel (" + imageName+")");
    xlabel("bits per pixel (bpp)");
    ylabel("PSNR (dB)");
    legend(["MATLAB benchmark", "Our regular algorithm (with DPCM)", ...
            "Our algorithm without DPCM"]);
    hold off;
end