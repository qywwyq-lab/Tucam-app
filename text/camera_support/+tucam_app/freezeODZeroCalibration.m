function snapshot=freezeODZeroCalibration(requested)
% Freeze only a small local profile at D3. No SDK or experimental-data scan.
snapshot=struct('requested',logical(requested),'available',false, ...
    'profile',[],'profileSHA256','','error','');
if ~snapshot.requested, return; end
try
    path=fullfile(fileparts(mfilename('fullpath')),'calibration_profiles','blank_20261106_465_474.json');
    fid=fopen(path,'rb'); assert(fid>0); closer=onCleanup(@()fclose(fid));
    bytes=fread(fid,Inf,'*uint8'); clear closer
    profile=jsondecode(native2unicode(bytes(:).','UTF-8'));
    assert(isscalar(profile) && profile.schemaVersion==1 && ...
        strcmp(profile.algorithm,'legacy-fr-global-bg-residual-v1'));
    assert(isscalar(profile.sourceCount) && profile.sourceCount>=5 && ...
        isscalar(profile.meanResidualOD) && isfinite(profile.meanResidualOD) && ...
        isscalar(profile.residualMeanSEOD) && isfinite(profile.residualMeanSEOD) && profile.residualMeanSEOD>=0);
    engine=java.security.MessageDigest.getInstance('SHA-256');
    engine.update(bytes);
    snapshot.profileSHA256=upper(reshape(dec2hex(typecast(engine.digest(),'uint8'),2).',1,[]));
    snapshot.profile=profile; snapshot.available=true;
catch ME
    snapshot.error=ME.message;
end
end
