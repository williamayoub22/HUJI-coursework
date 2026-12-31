clc,clear,close all

%relevent for questions 5 and 6
use_sync = 0;
use_mod = 0;

config = load("config.mat").config;

% ______________ q2.a ______________ 
disp("______________ q2.a ______________");
rect_signal = config.tpulserect;

plot(rect_signal);
xlabel("sample");
ylabel("signal");
title("Rect Pusle");

L2_norm = sum(rect_signal.^2);
disp("L2 norm of the t_pulse_rect is " + L2_norm);
disp(" ");
disp(" ");

% ______________ q2.b ______________  

%settings
config = load("config.mat").config;
infobits = randn(1,config.ninfobits)>0.5;
config.K = 10^4;
pulseType  = 0; % 0 - use rect

%run tx
[~,~,pulseTrain,~,Txfilteroutput] = TX(config,infobits,pulseType,use_sync,use_mod);
index_32_bit = (32-1)* config.Ts + 1;


figure;
% First subplot (top)
subplot(2, 1, 1);
plot(pulseTrain(1:index_32_bit));
title('rect Pulse Train');
xlabel('Sample Index');
ylabel('Amplitude');

% Second subplot (bottom)
subplot(2, 1, 2);
plot(Txfilteroutput(1:index_32_bit));
title('rect Tx Filter Output');
xlabel('Sample Index');
ylabel('Amplitude');


% ______________ q2.c ______________ 
disp("______________ q2.c ______________");
figure;
sinc_signal = config.tpulsesinc;

plot(sinc_signal);
xlabel("sample");
ylabel("signal");
title("sinc Pusle");

L2_norm = sum(sinc_signal.^2);
disp("L2 norm of the t_pulse_sinc is " + L2_norm);
disp(" ");
disp(" ");

% ______________ q2.d ______________  

%settings
config = load("config.mat").config;
infobits = randn(1,config.ninfobits)>0.5;
config.K = 10^4;
pulseType  = 1;


%run tx
[ChannelInVec,BPSK_bits,pulseTrain,tpulse,Txfilteroutput] = TX(config,infobits,pulseType,use_sync,use_mod);
index_32_bit = (32-1)* config.Ts + 1;


figure;
% First subplot (top)
subplot(2, 1, 1);
plot(pulseTrain(1:index_32_bit));
title('sinc Pulse Train');
xlabel('Sample Index');
ylabel('Amplitude');

% Second subplot (bottom)
subplot(2, 1, 2);
plot(Txfilteroutput(1:index_32_bit));
title('sinc Tx Filter Output');
xlabel('Sample Index');
ylabel('Amplitude');