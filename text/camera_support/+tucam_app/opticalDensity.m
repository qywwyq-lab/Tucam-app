function [OD, noise_OD, SNRGain, x1, x2, y1, y2, countperpixel, qc] = opticalDensity(folder, ODnumber, atomphoto, lightphoto, xmin, xmax, ymin, ymax)
% Compatible API. Count per pixel is now DARK-SUBTRACTED ADU, not im2double.
[OD,qc] = tucam_app.absorptionCore(folder,ODnumber,atomphoto,lightphoto,[xmin xmax ymin ymax],false);
x1=qc.roi(1); x2=qc.roi(2); y1=qc.roi(3); y2=qc.roi(4);
noise_OD=qc.noiseOD; SNRGain=1; countperpixel=qc.countPerPixelADU;
end
