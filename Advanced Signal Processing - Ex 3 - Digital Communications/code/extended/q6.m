clc,clear,close all

%% settings
config = load("config.mat").config;
SNR=100;
config.snrdB = SNR;
% create new infobits ~ber(0.5)
infobits = randn(1,config.ninfobits)>0.5;
config.K = 10^4;
pulseType  = 1; % 0 - rect, 1 - sinc
use_sync = 1; %if set to 1 Tx and Rx will use Sync
use_mod = 1; % use modulation iff set to 1


%% _______________ 6.a _______________
%run TX 
ChannelInVec = TX(config,infobits,pulseType,use_sync,use_mod);
%run channel 
ChannelOutVec = ChannelTXRX(config,ChannelInVec);
%run RX 
[rx,~,~,BER,~] = RX(config, ChannelOutVec,pulseType,infobits,use_sync,use_mod);
disp("_______________ 6.a _______________");
disp("BER is " + BER);



%% _______________ 6.b _______________
% load given info
RefInputMod = load("../reference/RefInputMod.mat");
ref_ChannelOut = RefInputMod.ChannelOutVec(:)';
ref_infobits = RefInputMod.infobits(:)';
% run Rx with given info
[rxbits,~,~,BER,beta] = RX(config, ref_ChannelOut,pulseType,ref_infobits,use_sync,use_mod);

disp("_______________ 6.b _______________");
disp("BER is " + BER);
disp("beta/2 is " + beta/2);



%% _______________ 6.c _______________

%settings
SNR_VEC = -15:2:15;
BER = zeros(1, length(SNR_VEC)); % Preallocate BER array
i = 1;
pulseType  = 1; % 0 - rect, 1 - sinc
use_sync = 1; %if set to 1 Tx and Rx will use Sync
use_mod = 1; % use modulation iff use_mod=1

for SNR = SNR_VEC
    % load config 
    config = load("config.mat").config;
    % update the snr
    config.snrdB = SNR;
    % create new infobits
    infobits = randn(1, config.ninfobits) > 0.5;
    % update K
    config.K = 10^4;
    % run the simulation
    ChannelInVec = TX(config, infobits, pulseType,use_sync,use_mod);
    ChannelOutVec = ChannelTXRX(config, ChannelInVec);
    % store the Ber in the BER vector
    [~, ~, ~, BER(i)] = RX(config, ChannelOutVec, pulseType, infobits,use_sync,use_mod);
    i = i + 1;
end

%plot
figure;
semilogy(SNR_VEC, BER, 'b-o', 'LineWidth', 1.5, 'MarkerSize', 8);
grid on;
title('Sinc Pulse With synchronization and modulation - BER vs. SNR Curve');
xlabel('SNR (dB)');
ylabel('Bit Error Rate (BER)');
