function limits=odColorLimits(app)
% Display-only color limits; never changes OD, masks, fit or atom numbers.
% Older native Apps without the lower-limit input retain their old bounds.
lower=-0.1;
if (isstruct(app) && isfield(app,'ODLowerLimitEditField')) || ...
        (isobject(app) && isprop(app,'ODLowerLimitEditField'))
    value=double(app.ODLowerLimitEditField.Value);
    if isscalar(value) && isfinite(value) && value<=0, lower=value; end
end
upper=double(app.scale.Value);
if ~isscalar(upper) || ~isfinite(upper), upper=0.5; end
limits=[lower max(0.01,upper)];
end
