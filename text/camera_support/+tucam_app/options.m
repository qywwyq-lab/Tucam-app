function opts=options
% Provisional QC thresholds in ADU; edit after photon-transfer calibration.
opts=struct('MinSignalADU',1,'DarkSigmaFactor',3, ...
    'FitMinProbeADU',500,'SaturationADU',Inf, ...
    'FringeMethod','legacy','NormalizePower',false);
% 500 ADU is a diagnostic starting point, not a physical optimum for all gains.
% Enter a MEASURED mode-specific linearity/saturation ceiling instead of Inf.
% Default to the original log-reference reconstruction and unnormalized OD.
% PCA + scalar power normalization remain explicit offline research options.
end
