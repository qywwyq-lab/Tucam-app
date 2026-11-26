function [sumOut,info]=calibrateODSumMod(snapshot,job,capture,q,legacySum,n)
% Diagnostic second-row calibration only. No Number of Atoms is input/output.
sumOut=legacySum;
info=struct('applied',false,'status','unavailable','reason','','message','', ...
    'scope','OD_sum_mod only; Number of Atoms unchanged','profileID','','profileSHA256','', ...
    'method','','legacyODSumMod',legacySum,'calibratedODSumMod',legacySum, ...
    'roiPixelCount',n,'baselineResidualOD',NaN,'removedODSum',0, ...
    'legacyEquivalentAtoms',legacySum*(16e-6)^2/76*1e15*double(job.imageRatio), ...
    'calibratedEquivalentAtoms',legacySum*(16e-6)^2/76*1e15*double(job.imageRatio), ...
    'equivalentAtomDifference',0);
try
    if ~snapshot.available, info=skip(info,'profile_unavailable','标定不可用，OD_sum_mod保留旧值'); return; end
    p=snapshot.profile;info.profileID=char(p.id);info.profileSHA256=char(snapshot.profileSHA256);
    if q.diagnosticOnly || ~isfinite(legacySum)
        info=skip(info,'input_quality_gate','有效背景不足，OD_sum_mod保留旧值'); return
    end
    if job.fringeEnabled
        if ~q.fringeAccepted,info=skip(info,'fringe_rejected','消条纹未成功，OD_sum_mod保留旧值');return;end
        method='fr'; expectedMethod='legacy-log-reference';
    else
        method='raw'; expectedMethod='dark-subtracted-log-ratio';
    end
    [matched,reasons]=matches(p,job,capture,q,n,expectedMethod);
    if ~matched,info=skip(info,'conditions_mismatch',strjoin(reasons,'；'));return;end
    baseline=double(p.baselines.(method).meanResidualOD);
    sumOut=double(legacySum)-double(n)*baseline;
    info.applied=true;info.status='applied';info.method=method;info.baselineResidualOD=baseline;
    info.removedODSum=double(n)*baseline;info.calibratedODSumMod=sumOut;
    info.calibratedEquivalentAtoms=sumOut*(16e-6)^2/76*1e15*double(job.imageRatio);
    info.equivalentAtomDifference=info.calibratedEquivalentAtoms-info.legacyEquivalentAtoms;
    info.message=sprintf('[OD_sum_mod空拍校准] %s：旧积分%.6f，新积分%.6f，差值等效%.1f原子；Number of Atoms保持旧计算。', ...
        method,legacySum,sumOut,info.equivalentAtomDifference);
catch ME
    sumOut=legacySum;info.calibratedODSumMod=legacySum;
    info.calibratedEquivalentAtoms=info.legacyEquivalentAtoms;info.equivalentAtomDifference=0;
    info=skip(info,'calibration_error',['检查异常，OD_sum_mod保留旧值：',ME.message]);
end
end

function info=skip(info,status,reason)
info.applied=false;info.status=status;info.reason=reason;
info.message=['[OD_sum_mod空拍校准未应用] ',reason,'；Number of Atoms保持旧计算。'];
end

function [matched,reasons]=matches(p,job,capture,q,n,expectedMethod)
c=p.conditions;reasons={};
check(double(job.atomCount)==c.atomCount && double(job.lightCount)==c.lightCount,'采集帧角色/数量不同');
check(isequal(double(q.roi(:)'),double(c.atomROI(:)')) && isequal(double(job.roi(:)'),double(c.atomROI(:)')),'原子ROI不同');
check(isequal(double(size(q.validMask)),double(c.imageShape(:)')),'图像尺寸不同');
check(n==c.roiPixelCount && q.validROIFraction==1 && q.goodIlluminationROIFraction==1,'ROI有效/照明像素与标定不同');
check(strcmp(q.fringeMethod,c.fringeMethod) && strcmp(q.processingMethod,expectedMethod) && ~q.powerNormalizationApplied,'OD/消条纹算法不同');
check(q.fitMinProbeADU==c.fitMinProbeADU,'照明门限不同');
check(q.firstProbeROIDarkSubMedianADU>=c.probeROIMedianADUMin && q.firstProbeROIDarkSubMedianADU<=c.probeROIMedianADUMax,'参考探针计数超出标定范围');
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
    for k=1:numel(names),key=names{k};check(isfield(a.roi,key) && double(a.roi.(key))==double(c.hardwareROI.(key)),['硬件图像范围不同：',key]);end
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
for k=1:numel(p.modelSources)
    item=p.modelSources(k);path=which(item.functionName);
    check(~isempty(path) && strcmp(fileHash(path),item.sha256),['处理代码版本不同：',char(item.functionName)]);
end
matched=isempty(reasons);
    function check(condition,message)
        if ~(isscalar(condition) && islogical(condition) && condition),reasons{end+1}=message;end
    end
end
function value=fileHash(path)
fid=fopen(path,'rb');assert(fid>0);cleanup=onCleanup(@()fclose(fid)); %#ok<NASGU>
engine=java.security.MessageDigest.getInstance('SHA-256');engine.update(fread(fid,Inf,'*uint8'));
value=upper(reshape(dec2hex(typecast(engine.digest(),'uint8'),2).',1,[]));
end
