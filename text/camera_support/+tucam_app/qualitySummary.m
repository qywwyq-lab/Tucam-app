function summary=qualitySummary(quality)
% Compact serializable QC; image arrays remain in the saved MAT file.
summary=quality;
imageFields={'validMask','goodIlluminationMask','diagnosticValidMask', ...
    'diagnosticOD','probeMinusDark'};
remove=imageFields(isfield(summary,imageFields));
if ~isempty(remove), summary=rmfield(summary,remove); end
end
