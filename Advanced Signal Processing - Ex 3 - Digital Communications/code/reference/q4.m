clc,clear,close all

%relevent for questions 5 and 6
use_sync = 0;
use_mod = 0;

%settings
config = load("config.mat").config;
SNR=100;
config.snrdB = SNR;
% create new infobits ~ber(0.5)
infobits = randn(1,config.ninfobits)>0.5;

%this can be changed by the user
config.K = 10^4;

% 0 - rect, 1 - sinc
pulseType  = 0;



%% _______________ 4.a _______________
% run the Tx,channel and Rx
ChannelInVec = TX(config,infobits,pulseType,use_sync,use_mod);
ChannelOutVec = ChannelTXRX(config,ChannelInVec);
[~,matchedFilterOutput,optimal_sampling_point,~] = RX(config, ChannelOutVec,pulseType,infobits,use_sync,use_mod);

% update tpulse to be rect/sinc
if (pulseType == 0)
    tpulse = config.tpulserect;
else
    tpulse = config.tpulsesinc;
end

% plotting settings
start_idx = optimal_sampling_point - 5000;
end_idx = optimal_sampling_point + 5000;

%plot
figure;
plot(start_idx:end_idx, matchedFilterOutput(start_idx:end_idx), 'b'); % Blue line plot
hold on;
plot(optimal_sampling_point, matchedFilterOutput(optimal_sampling_point), 'rx', 'MarkerSize', 10, 'LineWidth', 2); % Red 'x' marker
hold off;

% Labels and Title
xlabel('Sample Index');
ylabel('Matched Filter Output');
title('Matched Filter Output around the Optimal First Sampling Point');
legend('Matched Filter Output', 'Optimal Sampling Point');


%{
%% _______________ 4.b _______________
% use Rx on the ref file
RefInputRect = load("RefInputRect.mat");
[~,~,~,BER] = RX(config, RefInputRect.ChannelOutVec,pulseType,RefInputRect.infobits,use_sync,use_mod);

% display the found BER
disp("_____________ Question 4.b _____________");
disp("BER = " + BER);
%}

%% _______________ 4.c _______________
%settings
SNR_VEC = -15:2:15;
BER = zeros(1, length(SNR_VEC)); 
i = 1;

%run the simulation for diff SNR
%plot diffrent SNR,BER values for Tx and Rx and channel
for SNR = SNR_VEC
    config = load("config.mat").config;
    %update SNR
    config.snrdB = SNR;
    %create infobits ~ ber(0.5)
    infobits = randn(1, config.ninfobits) > 0.5;
    % update K
    config.K = 10^4;
    % use rect pulse
    pulseType = 0;
    % run simulation
    ChannelInVec = TX(config, infobits, pulseType,use_sync,use_mod);
    ChannelOutVec = ChannelTXRX(config, ChannelInVec);
    [~, ~, ~, BER(i)] = RX(config, ChannelOutVec, pulseType, infobits,use_sync,use_mod);
    %update BER and BER Vec index.
    i = i + 1;
end

%plot
figure;
semilogy(SNR_VEC, BER, 'b-o', 'LineWidth', 1.5, 'MarkerSize', 8);
grid on;
title('Rect Pulse BER vs. SNR Curve');
xlabel('SNR (dB)');
ylabel('Bit Error Rate (BER)');
legend('BER Performance', 'Location', 'SouthWest');



%{
%% _______________ 4.d _______________
% settings
config = load("config.mat").config;
SNR=100;
config.snrdB = SNR; % update the config SNR
infobits = randn(1,config.ninfobits)>0.5; % create Infobits
config.K = 10^4;
pulseType  = 1; % 0 - rect, 1 - sinc

% run sim
ChannelInVec = TX(config,infobits,pulseType,use_sync,use_mod);
ChannelOutVec = ChannelTXRX(config,ChannelInVec);
RefInputRect = load("RefInputSinc.mat");
[~,~,~,BER] = RX(config, RefInputRect.ChannelOutVec,pulseType,RefInputRect.infobits,use_sync,use_mod);

% display BER
disp("_____________ Question 4.d _____________");
disp("BER = " + BER);
%}


%% _______________ 4.e _______________
% settings
SNR_VEC = -15:2:15;
BER = zeros(1, length(SNR_VEC)); % Preallocate BER array
i = 1;


% run the simulation for diff SNR values
for SNR = SNR_VEC
    config = load("config.mat").config;
    %update SNR
    config.snrdB = SNR;
    %create infobits ~ ber(0.5)
    infobits = randn(1, config.ninfobits) > 0.5;
    % update K
    config.K = 10^4;
    % use sinc pulse 
    pulseType = 1;
    % run simulation
    ChannelInVec = TX(config, infobits, pulseType,use_sync,use_mod);
    ChannelOutVec = ChannelTXRX(config, ChannelInVec);
    [~, ~, ~, BER(i)] = RX(config, ChannelOutVec, pulseType, infobits,use_sync,use_mod);
    %update index of BER
    i = i + 1;
end

% plot diffrent SNR,BER values for Tx and Rx and channel
figure;
semilogy(SNR_VEC, BER, 'b-o', 'LineWidth', 1.5, 'MarkerSize', 8);
grid on;
title('Sinc Pulse BER vs. SNR Curve');
xlabel('SNR (dB)');
ylabel('Bit Error Rate (BER)');
legend('BER Performance', 'Location', 'SouthWest');