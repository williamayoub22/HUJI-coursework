clc,clear,close all

%relevent for questions 5 and 6
use_sync = 0;
use_mod = 0;

% ______________ q3.a ______________

config = load("config.mat").config;
% create new infobits ~ber(0.5)
infobits = randn(1,config.ninfobits)>0.5;
config.K = 10^4;
pulseType  = 1; % 0 - rect, 1 - sinc

SNR_values = [100, 60, 20, 10]; % given SNR values
num_samples = 4 * config.Fs; % first 4 seconds

for i = 1:length(SNR_values)
    SNR = SNR_values(i);
    config.snrdB = SNR;
    
    % Transmit and receive through the channel
    ChannelInVec = TX(config, infobits, pulseType,use_sync,use_mod);
    ChannelOutVec = ChannelTXRX(config, ChannelInVec);
    
    % Create a figure for each SNR value
    figure;
    
    % Top subplot: Channel input
    subplot(2, 1, 1);
    plot(ChannelInVec(1:num_samples));
    title(['Channel Input (SNR = ', num2str(SNR), ' dB)']);
    xlabel('Sample Index');
    ylabel('Amplitude');
    
    % Bottom subplot: Channel output
    subplot(2, 1, 2);
    plot(ChannelOutVec(1:num_samples));
    title(['Channel Output (SNR = ', num2str(SNR), ' dB)']);
    xlabel('Sample Index');
    ylabel('Amplitude');
end