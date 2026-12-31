clc,clear,close all;


%% _______________ 7.a _______________
%{

clear sound;

disp("_______________ 7.a _______________")
config = load("config.mat").config;
transmittedText = 'test transmission';
infobits = text2bitstream(transmittedText);
config.K = length(infobits);
ChannelInVec = TX(config,[config.synchbits,infobits(:)']);
ChannelOutVec = ChannelTXRXAudio(config,ChannelInVec);
[Bits] = RX(config, ChannelOutVec);
recivedText = bitstream2text(Bits);


disp("The Recived Text is: '" + recivedText+"'");

clear sound;
%}


%% _______________ 7.b _______________
% run Rx with given files
config = load("config.mat").config;
config.K = 200;

RefInputAudio = load("RefInputAudio.mat");
%fix dims
ref_ChannelOut = RefInputAudio.ChannelOutVec(:)';
[rxbits] = RX(config, ref_ChannelOut);
% turn bits into text and display it
recivedText = bitstream2text(rxbits);
disp("_______________ 7.b _______________");
disp("The Recived Text is: '" + recivedText+"'");



