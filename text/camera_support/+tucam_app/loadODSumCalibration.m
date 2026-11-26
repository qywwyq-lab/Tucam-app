function snapshot=loadODSumCalibration
% Frozen once at processing start. No App, camera or SDK access.
snapshot=struct('available',false,'profile',[],'profileSHA256','','error','');
try
    path=fullfile(fileparts(mfilename('fullpath')),'calibration_profiles','odsum_mod_blank_20261106_465_474.json');
    fid=fopen(path,'rb'); assert(fid>0); cleanup=onCleanup(@()fclose(fid));
    bytes=fread(fid,Inf,'*uint8'); clear cleanup
    profile=jsondecode(native2unicode(bytes(:).','UTF-8'));
    assert(isscalar(profile) && profile.schemaVersion==1 && ...
        strcmp(profile.algorithm,'diagnostic-odsum-mod-zero-only-v1'));
    for field={'raw','fr'}
        b=profile.baselines.(field{1});
        assert(isscalar(b.meanResidualOD) && isfinite(b.meanResidualOD));
    end
    engine=java.security.MessageDigest.getInstance('SHA-256');engine.update(bytes);
    snapshot.profileSHA256=upper(reshape(dec2hex(typecast(engine.digest(),'uint8'),2).',1,[]));
    snapshot.profile=profile;snapshot.available=true;
catch ME
    snapshot.error=ME.message;
end
end
