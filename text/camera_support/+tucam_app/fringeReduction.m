function [OD,noise_OD,SNRGain,qc] = fringeReduction(folder,ODnumber,numberofbg,atomphoto,roi_xmin,roi_ymin,roi_xmax,roi_ymax)
% Report the background-noise ratio appropriate to the selected FR method.
[OD,qc] = tucam_app.absorptionCore(folder,ODnumber,atomphoto,numberofbg, ...
    [roi_xmin roi_xmax roi_ymin roi_ymax],true);
noise_OD=qc.noiseOD;
SNRGain=1;
if strcmp(qc.fringeMethod,'legacy')
    SNRGain=qc.backgroundGain;
elseif strcmp(qc.fringeMethod,'pca')
    SNRGain=qc.heldoutGain;
end
% This gain is a background-noise ratio, NOT a measured atom-signal SNR gain.
% Legacy uses the fitted background; it is not an independent validation.
end
