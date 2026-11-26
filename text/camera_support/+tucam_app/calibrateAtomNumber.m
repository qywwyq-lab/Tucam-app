function [number,info]=calibrateAtomNumber(job,capture,quality,uncalibratedNumber,bgCorrectedSum,roiPixelCount)
% Only select calibrated direct-integral N. Never edits OD, masks or fits.
number=uncalibratedNumber;
info=struct('requested',false,'applied',false,'status','disabled','reason','', ...
    'message','','profileID','','profileSHA256','', ...
    'uncalibratedAtomNumber',uncalibratedNumber,'selectedAtomNumber',number, ...
    'roiPixelCount',roiPixelCount,'backgroundCorrectedODSum',bgCorrectedSum, ...
    'baselineResidualOD',NaN,'calibratedODSum',NaN, ...
    'calibrationMeanSEOD',NaN,'calibrationMeanUncertaintyAtoms',NaN);
if ~isfield(job,'odZeroCalibration') || ~isstruct(job.odZeroCalibration) || ...
        ~isfield(job.odZeroCalibration,'requested') || ~job.odZeroCalibration.requested
    return
end
info.requested=true;
try
    snapshot=job.odZeroCalibration;
    if ~snapshot.available
        info=skip(info,'profile_unavailable','标定文件不可用，保留原原子数'); return
    end
    profile=snapshot.profile; info.profileID=char(profile.id); info.profileSHA256=char(snapshot.profileSHA256);
    if job.fitEnabled
        info=skip(info,'fit_unchanged','Fit含自由常数背景，沿用原拟合原子数'); return
    end
    if ~job.fringeEnabled
        info=skip(info,'fringe_off','消条纹未开启，保留原直接积分原子数'); return
    end
    if ~isfinite(uncalibratedNumber) || quality.diagnosticOnly || ~quality.fringeAccepted
        info=skip(info,'input_quality_gate','OD定量或消条纹未通过，保留原结果'); return
    end
    [matched,reasons]=matches(profile,job,capture,quality,roiPixelCount);
    if ~matched
        info=skip(info,'conditions_mismatch',strjoin(reasons,'；')); return
    end
    if ~isfinite(bgCorrectedSum)
        info=skip(info,'background_unavailable','可靠亮背景积分不可用，保留原结果'); return
    end
    info.baselineResidualOD=double(profile.meanResidualOD);
    info.calibratedODSum=double(bgCorrectedSum)-double(roiPixelCount)*info.baselineResidualOD;
    number=info.calibratedODSum*(16e-6)^2/76*1e15*double(job.imageRatio);
    info.selectedAtomNumber=number;
    info.calibrationMeanSEOD=double(profile.residualMeanSEOD);
    info.calibrationMeanUncertaintyAtoms=double(roiPixelCount)*info.calibrationMeanSEOD* ...
        (16e-6)^2/76*1e15*double(job.imageRatio);
    info.applied=true; info.status='applied';
    info.message=sprintf('[空拍零点校准已应用] N=%.1f；校准前N=%.1f；b0=%.7f OD；标定2026-11-06/465–474。', ...
        number,uncalibratedNumber,info.baselineResidualOD);
catch ME
    number=uncalibratedNumber;
    info.selectedAtomNumber=number;
    info=skip(info,'calibration_error',['标定检查异常，保留原结果：',ME.message]);
end
end

function info=skip(info,status,reason)
info.applied=false; info.status=status; info.reason=reason;
info.message=['[空拍零点校准未应用] ',reason,'。'];
end

function [matched,reasons]=matches(profile,job,capture,q,n)
c=profile.conditions; reasons={};
check(double(job.atomCount)==c.atomCount && double(job.lightCount)==c.lightCount,'采集帧角色/数量不同');
check(isequal(double(q.roi(:)'),double(c.atomROI(:)')) && ...
    isequal(double(job.roi(:)'),double(c.atomROI(:)')),'原子ROI不同');
check(isequal(double(size(q.validMask)),double(c.imageShape(:)')),'图像尺寸不同');
check(n==c.roiPixelCount && q.validROIFraction==1 && q.goodIlluminationROIFraction==1,'原子ROI有效/照明像素与标定不同');
check(strcmp(q.fringeMethod,c.fringeMethod) && strcmp(q.processingMethod,c.processingMethod) && ...
    ~q.powerNormalizationApplied,'OD/消条纹算法不同');
check(q.fitMinProbeADU==c.fitMinProbeADU,'照明门限不同');
check(q.firstProbeROIDarkSubMedianADU>=c.probeROIMedianADUMin && ...
    q.firstProbeROIDarkSubMedianADU<=c.probeROIMedianADUMax,'参考探针计数超出标定范围');

if ~isfield(capture,'actual_settings')
    check(false,'缺少实际相机参数');
else
    a=capture.actual_settings;
    check(a.properties.TUIDP_GLOBALGAIN.value==c.modeValue,'相机增益模式不同');
    check(a.capabilities.TUIDC_SHUTTER.value==c.shutterValue,'快门模式不同');
    check(a.capabilities.TUIDC_ATEXPOSURE.value==c.autoExposureValue,'自动曝光状态不同');
    check(abs(double(capture.actual_exposure_ms)-c.actualExposureMS)<=c.exposureToleranceMS,'曝光不同');
    check(a.temperature.supported && abs(a.temperature.target_C-c.targetTemperatureC)<=c.targetTemperatureToleranceC && ...
        abs(a.temperature.current_C-c.targetTemperatureC)<=c.currentTemperatureToleranceC,'温度条件不同');
    names=fieldnames(c.hardwareROI);
    for k=1:numel(names)
        key=names{k}; check(isfield(a.roi,key) && double(a.roi.(key))==double(c.hardwareROI.(key)),['硬件图像范围不同：',key]);
    end
end
if ~isfield(capture,'timestamp_verification') || ~isfield(capture.timestamp_verification,'intervals_ms')
    check(false,'缺少时间戳间隔');
else
    intervals=double(capture.timestamp_verification.intervals_ms(:));
    if numel(intervals)~=c.lightCount+1
        check(false,'时间戳间隔数量不同');
    else
        check(abs(intervals(1)-c.atomToProbeMS)<=c.intervalToleranceMS,'原子帧到首参考间隔不同');
        check(all(abs(intervals(2:end-1)-c.probeToProbeMS)<=c.intervalToleranceMS),'参考帧间隔不同');
        check(abs(intervals(end)-c.probeToDarkMS)<=c.intervalToleranceMS,'末参考到暗帧间隔不同');
    end
end
for k=1:numel(profile.modelSources)
    item=profile.modelSources(k); path=which(item.functionName);
    check(~isempty(path) && strcmp(fileHash(path),item.sha256),['处理代码版本不同：',char(item.functionName)]);
end
matched=isempty(reasons);
    function check(condition,message)
        if ~(isscalar(condition) && islogical(condition) && condition), reasons{end+1}=message; end
    end
end

function value=fileHash(path)
fid=fopen(path,'rb'); assert(fid>0); closer=onCleanup(@()fclose(fid)); %#ok<NASGU>
engine=java.security.MessageDigest.getInstance('SHA-256'); engine.update(fread(fid,Inf,'*uint8'));
value=upper(reshape(dec2hex(typecast(engine.digest(),'uint8'),2).',1,[]));
end
