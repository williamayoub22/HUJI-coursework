function [ChannelOutVec] = ChannelTXRX(config,ChannelInVec)
    %get the snr from config
    SNR = config.snrdB;
    % define the var of teh noise
    sigma = 10^(-SNR/20);
    % create noise
    noiseVec = randn(1,length(ChannelInVec)) * sigma;
    % add noise to the signal
    ChannelOutVec  = ChannelInVec + noiseVec;
end

