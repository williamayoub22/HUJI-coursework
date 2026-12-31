function ChannelInVec = TX(config,infobits)
    
    %% settings
    pulseType = 1; % use sinc t-pulse
    use_mod = 1; % use modulation
    
    % infobits -> row vector
    infobits = infobits(:)';
    
    %% determine pulse type
    if (pulseType == 0)
        tpulse = config.tpulserect;
    else
        tpulse = config.tpulsesinc;
    end

    %% basic TX - generate the bits
    BPSK_bits = 1 - 2*infobits; % signal of -1 and 1
    pulseTrain = upsample(BPSK_bits,config.Ts);
    Txfilteroutput = conv(tpulse,pulseTrain); 
    
    %% TX with Mod
    if(use_mod==1)
        w0 = 2*pi * config.Fc/config.Fs;
        Txfilteroutput = Txfilteroutput .* cos(w0*(0:length(Txfilteroutput)-1));
    end

    
    %% add a min of silence in the berggining and 4 min at the end
    ChannelInVec = [zeros(1,config.Fs),Txfilteroutput,zeros(1,4*config.Fs)];
end

