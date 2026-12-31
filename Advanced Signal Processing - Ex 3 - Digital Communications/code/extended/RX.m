function [rx_bits,matchedFilterOutput,start_sampling_point,BER,beta] = RX(config, ChannelOutVec,pulseType,infobits,use_sync,use_mod)
    
    %% fix dims
    ChannelOutVec = ChannelOutVec(:)';
    infobits = infobits(:)';
    

    %% determine pulse type
    if (pulseType == 0)
        tpulse = config.tpulserect;
    else
        tpulse = config.tpulsesinc;
    end
    

    %% Rx With Mod
    if(use_mod == 1)
        % mult by cos
        w0 = 2*pi * config.Fc/config.Fs;
        ChannelOutVec =  ChannelOutVec  .* cos(w0*(0:length(ChannelOutVec)-1));
        ChannelOutVec = conv(ChannelOutVec,config.RxLPFpulse);
    end

    %% RX with Sync
    if(use_sync==1)
        % matched filter for sync
        synchrofilter = conv(flip(config.synchsymbol),ChannelOutVec);
        % find max in the matched filter
        [max_abs,idx_sync] = max(abs(synchrofilter(1:4*config.Fs)));
        
        %% calc betta and update ChannelOutVec 
        if(use_mod == 1)
            %calc beta
            L2_synchsymbol = sum(config.synchsymbol.^2);
            beta = 2*(max_abs / L2_synchsymbol);
            % find beta sign
            if(synchrofilter(idx_sync)<0)
               beta = -beta;
            end
            % update ChannelOutVec
            ChannelOutVec = ChannelOutVec / (beta/2);
        end
        
        % calc first infobit index
        optimal_sample_point = idx_sync - length(config.synchsymbol) + config.nsynchbits * config.Ts + length(tpulse);
        start_sampling_point = optimal_sample_point;
    else
        % remove the sec of scilence and the convolution samples (L)
        start_sampling_point = config.Fs + length(tpulse);
        beta = 0;
    end

    %% basic Rx
    %matchedFilterOutput = filter(flip(tpulse),1,ChannelOutVec);
    matchedFilterOutput = conv(flip(tpulse),ChannelOutVec);
    % Define the Optimal First Sampling Point
    sampledSignal = matchedFilterOutput(start_sampling_point:config.Ts:end);
    % fix vec length
    sampledSignal=sampledSignal(1:config.K);
    % BPSK Detection: Sign function to recover symbols
    detectedSymbols = sign(sampledSignal);
    % Map Symbols (+1/-1) back to Bits (0/1)
    rx_bits = (detectedSymbols == -1);
    % Compute Bit Error Rate (BER)
    BER = mean(infobits ~= rx_bits);
end

