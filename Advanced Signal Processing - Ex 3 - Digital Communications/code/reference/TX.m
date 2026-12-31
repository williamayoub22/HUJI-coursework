function [ChannelInVec,BPSK_bits,pulseTrain,tpulse,Txfilteroutput] = TX(config,infobits,pulseType,use_sync,use_mod)
    
    infobits = infobits(:)';
    
    %% TX with Sync
    if(use_sync==1)
        infobits = [config.synchbits,infobits];
    end
    
    %% basic TX
    BPSK_bits = 1 - 2*infobits; % 0->1, 1->-1
    pulseTrain = upsample(BPSK_bits,config.Ts);
    
    %calc tpulse
    rect_signal = config.tpulserect;
    sinc_signal = config.tpulsesinc;
    if (pulseType == 0)
        tpulse = rect_signal;
    else
        tpulse = sinc_signal;
    end
    
    % calc the transimssion signal
    Txfilteroutput = conv(tpulse,pulseTrain); 
    
    %% TX with Mod
    if(use_mod==1)
        w0 = 2*pi * config.Fc/config.Fs;
        %ChannelInVec = ChannelInVec .* cos(w0*(0:length(ChannelInVec)-1));
        Txfilteroutput = Txfilteroutput .* cos(w0*(0:length(Txfilteroutput)-1));
    end

    
    %% add a min of silence in the berggining and 4 min at the end
    ChannelInVec = [zeros(1,config.Fs),Txfilteroutput,zeros(1,4*config.Fs)];
    
end

