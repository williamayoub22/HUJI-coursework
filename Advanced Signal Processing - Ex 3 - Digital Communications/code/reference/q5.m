clc,clear,close all

%%settings
config = load("config.mat").config;
SNR=100;
config.snrdB = SNR;
% create new infobits ~ber(0.5)
infobits = randn(1,config.ninfobits)>0.5;
config.K = 10^4;
pulseType  = 1; % 0 - rect, 1 - sinc
use_sync = 1; %if set to 1 Tx and Rx will use Sync
use_mod = 0; % use modulation (q6)

%{
%% _______________ 5.c _______________
%run the simulation
ChannelInVec = TX(config,infobits,pulseType,use_sync,use_mod);
ChannelOutVec = ChannelTXRX(config,ChannelInVec);
[~,~,~,BER] = RX(config, ChannelOutVec,pulseType,infobits,use_sync,use_mod);
disp("_______________ 5.c _______________");
disp("BER is " + BER);
%}

%{
%% _______________ 5.d _______________
%run the Rx with given ref files
RefInputSynch=load("RefInputSynch.mat");
[~,~,~,BER] = RX(config,RefInputSynch.ChannelOutVec,pulseType,RefInputSynch.infobits,use_sync,use_mod);
disp("_______________ 5.d _______________");
disp("BER is " + BER);
%}

%% _______________ 5.e _______________
%% settings
SNR_VEC = -15:2:15;
BER = zeros(1, length(SNR_VEC)); % Preallocate BER array
i = 1;
pulseType  = 1; % 0 - rect, 1 - sinc
use_sync = 1; %if set to 1 Tx and Rx will use Sync

%% run sim for diffrent SNR values
for SNR = SNR_VEC
    config = load("config.mat").config;
    %update SNR
    config.snrdB = SNR;
    %create infobits ~ ber(0.5)
    infobits = randn(1, config.ninfobits) > 0.5;
    % update K
    config.K = 10^4;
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
title('Sinc Pulse With Sync - BER vs. SNR Curve');
xlabel('SNR (dB)');
ylabel('Bit Error Rate (BER)');




%% _______________ q4 grpah with q5 (with and without sync) _______________
%{
SNR_VEC = -15:2:15;
BER2 = zeros(1, length(SNR_VEC)); % Preallocate BER array
i = 1;
pulseType  = 1; % 0 - rect, 1 - sinc
use_sync = 0; %if set to 1 Tx and Rx will use Sync

for SNR = SNR_VEC
    config = load("config.mat").config;
    config.snrdB = SNR;
    infobits = randn(1, config.ninfobits) > 0.5;
    config.K = 10^4;
    ChannelInVec = TX(config, infobits, pulseType,use_sync,use_mod);
    ChannelOutVec = ChannelTXRX(config, ChannelInVec);
    [~, ~, ~, BER2(i)] = RX(config, ChannelOutVec, pulseType, infobits,use_sync,use_mod);
    i = i + 1;
end

hold on
semilogy(SNR_VEC, BER2, 'r-o', 'LineWidth', 1.5, 'MarkerSize', 8);
grid on;
title('Sinc Pulse With Sync - BER vs. SNR Curve');
xlabel('SNR (dB)');
ylabel('Bit Error Rate (BER)');
legend('with sync', 'without sync');

%}