function result = processSavedSequence(job)
% Pure processing worker. The job is frozen before acquisition is released.
% No App handles, SDK calls, Arduino operations, or graphics are used here.
required={'id','originalPath','processPath','settingPath','groupNumber', ...
    'atomCount','lightCount','roi','imageRatio','fitEnabled','fringeEnabled', ...
    'saveFigures','colorLimits','displayOptions','settingsText','createdUTC'};
for field=required
    assert(isfield(job,field{1}),'LivePipeline:Job','Missing frozen job field: %s',field{1});
end
validateattributes(job.atomCount,{'numeric'},{'scalar','integer','positive'});
validateattributes(job.lightCount,{'numeric'},{'scalar','integer','positive'});
validateattributes(job.imageRatio,{'numeric'},{'scalar','real','finite','positive'});
validateattributes(job.roi,{'numeric'},{'real','finite','vector','numel',4});
if ~isfolder(job.processPath), mkdir(job.processPath); end
if ~isfolder(job.settingPath), mkdir(job.settingPath); end
total=tic;
result=struct('id',char(job.id),'groupNumber',double(job.groupNumber), ...
    'createdUTC',char(job.createdUTC),'success',false,'messages',{{}}, ...
    'plots',{{}},'atomRaw',[],'probeRaw',[],'darkRaw',[],'maxPixel',NaN, ...
    'tableData',{{}},'columnNames',{{}},'outputs',[],'timings',struct);
result.timings.startedUTC=utcNow();
expectedTotal=double(job.atomCount+job.lightCount+1);
[captureQC,captureMessage]=tucam_app.checkCaptureQuality(fullfile(job.originalPath,'capture_metadata.json'));
assert(double(captureQC.saved_frames)==expectedTotal && double(captureQC.expected_frames)==expectedTotal, ...
    'Camera:FrameCount','Saved/job expected frame counts disagree (%d/%d).',double(captureQC.saved_frames),expectedTotal);
result.captureQuality=captureQC;
result.messages={captureMessage};
settingsFile=fullfile(job.settingPath,'Settings.txt');
if isfile(settingsFile)
    assert(strcmp(fileread(settingsFile),char(job.settingsText)), ...
        'LivePipeline:SettingsMismatch','Settings.txt differs from the frozen acquisition job.');
else
    writeText(settingsFile,char(job.settingsText));
end
part=tic;
result.atomRaw=double(imread(fullfile(job.originalPath,'1.tif')));
result.probeRaw=double(imread(fullfile(job.originalPath,sprintf('%d.tif',job.atomCount+1))));
result.darkRaw=double(imread(fullfile(job.originalPath,sprintf('%d.tif',expectedTotal))));
result.maxPixel=max(result.atomRaw(:));
result.timings.readPreview=toc(part);
loopLimit=double(job.atomCount); requestedROI=double(job.roi(:)');
numAtoms_out=zeros(1,loopLimit); ODsum_mod_out=zeros(1,loopLimit);
ODsum_out=zeros(1,loopLimit); noiseOD_out=zeros(1,loopLimit);
count_out=zeros(1,loopLimit); radius_out=zeros(1,loopLimit);
SNRGain_out=zeros(1,loopLimit); noiseFR_out=zeros(1,loopLimit);
result.plots=cell(1,loopLimit);
uncalibratedNumAtoms_out=nan(1,loopLimit);
calibrationInfo=cell(1,loopLimit);
result.timings.rawOD=zeros(1,loopLimit);
result.timings.fringe=zeros(1,loopLimit);
result.timings.fit=zeros(1,loopLimit);
result.timings.saveNumeric=zeros(1,loopLimit);
for ODnum=1:loopLimit
    part=tic;
    [OD_raw,noise_OD,~,~,~,~,~,countperpixel,quality]=tucam_app.opticalDensity( ...
        job.originalPath,ODnum,job.atomCount,job.lightCount, ...
        requestedROI(1),requestedROI(2),requestedROI(3),requestedROI(4));
    result.timings.rawOD(ODnum)=toc(part);
    xmin=quality.roi(1); xmax=quality.roi(2); ymin=quality.roi(3); ymax=quality.roi(4);
    [M,N]=size(OD_raw); mask=zeros(M,N); antimask=ones(M,N);
    mask(ymin:ymax,xmin:xmax)=1; antimask(ymin:ymax,xmin:xmax)=0;
    OD_processed=OD_raw; noise_final=noise_OD; SNRGain_val=NaN;
    if job.fringeEnabled
        part=tic;
        [OD_FR,noise_FR,gain,quality]=tucam_app.fringeReduction(job.originalPath, ...
            ODnum,job.lightCount,job.atomCount,requestedROI(1),requestedROI(3),requestedROI(2),requestedROI(4));
        OD_processed=real(OD_FR); noise_final=noise_FR; SNRGain_val=gain;
        result.timings.fringe(ODnum)=toc(part);
    end
    quality.displayOptions=job.displayOptions;
    result.messages{end+1,1}=['[图像质控] ',quality.statusMessage];
    if quality.diagnosticOnly, SNRGain_val=NaN; end
    masked_OD=OD_processed; masked_OD(mask==0)=NaN;
    backgroundPixels=OD_processed(antimask==1 & quality.goodIlluminationMask & isfinite(OD_processed));
    signalPixels=OD_processed(mask==1 & isfinite(OD_processed));
    ODsum_mod=sum(signalPixels)-mean(backgroundPixels)*numel(signalPixels);
    OD_diagnostic=quality.diagnosticOD;
    part=tic;
    save(fullfile(job.processPath,sprintf('OD_quality_%d.mat',ODnum)), ...
        'quality','OD_processed','OD_raw','OD_diagnostic');
    result.timings.saveNumeric(ODnum)=toc(part);

    NumberofAtoms=NaN; radius_val=NaN; image_Fit=[];
    fitDiagnostics=struct('status','fit_disabled','accepted',false);
    part=tic;
    if quality.diagnosticOnly || min(quality.validROIFraction,quality.goodIlluminationROIFraction)<0.95
        fitDiagnostics.status='input_quality_gate';
        result.messages{end+1,1}='[拟合状态] ROI/照明条件未通过，原子数保留 NaN。';
    elseif job.fitEnabled
        try
            [App_fit,~,~,sxpp,sypp,~,~,~,image_Fit,fitDiagnostics]=tucam_app.fitGaussianSaved(masked_OD);
            if fitDiagnostics.accepted
                NumberofAtoms=App_fit*2*pi*sxpp*sypp*(16e-6)^2/76*1e15*job.imageRatio;
                radius_val=sqrt((sxpp^2+sypp^2)/2)*(16e-6)*1000;
            else
                image_Fit=[];
                result.messages{end+1,1}=sprintf('[拟合状态] Atom %d: %s；原子数保留 NaN。',ODnum,fitDiagnostics.status);
            end
        catch ME
            NumberofAtoms=NaN; radius_val=NaN; image_Fit=[];
            fitDiagnostics=struct('status','exception','accepted',false,'identifier',ME.identifier, ...
                'message',ME.message,'stack',ME.stack);
            result.messages{end+1,1}=sprintf('[拟合异常] Atom %d: %s (%s)',ODnum,ME.message,ME.identifier);
        end
    else
        NumberofAtoms=sum(masked_OD(:),'omitnan')*(16e-6)^2/76*1e15*job.imageRatio;
    end
    uncalibratedNumAtoms_out(ODnum)=NumberofAtoms;
    [NumberofAtoms,calibrationInfo{ODnum}]=tucam_app.calibrateAtomNumber( ...
        job,captureQC,quality,NumberofAtoms,ODsum_mod,numel(signalPixels));
    if calibrationInfo{ODnum}.requested
        result.messages{end+1,1}=calibrationInfo{ODnum}.message;
    end
    result.timings.fit(ODnum)=toc(part);
    part=tic;
    try
        save(fullfile(job.processPath,sprintf('Fit_diagnostics_%d.mat',ODnum)),'fitDiagnostics');
    catch ME
        result.messages{end+1,1}=sprintf('[拟合诊断保存失败] Atom %d: %s',ODnum,ME.message);
    end
    % Quantitative arrays are archived regardless of PNG/FIG preference.
    if ODnum==1
        save(fullfile(job.processPath,'OD_FR.mat'),'OD_processed','-mat');
        if job.fitEnabled && ~isempty(image_Fit)
            save(fullfile(job.processPath,'OD_fit_2D.mat'),'image_Fit');
        end
    end
    result.timings.saveNumeric(ODnum)=result.timings.saveNumeric(ODnum)+toc(part);
    numAtoms_out(ODnum)=NumberofAtoms; ODsum_mod_out(ODnum)=ODsum_mod;
    ODsum_out(ODnum)=sum(masked_OD(:),'omitnan'); noiseOD_out(ODnum)=noise_OD;
    count_out(ODnum)=countperpixel; radius_out(ODnum)=radius_val;
    SNRGain_out(ODnum)=SNRGain_val; noiseFR_out(ODnum)=noise_final;
    result.plots{ODnum}=struct('raw',OD_raw,'processed',OD_processed,'quality',quality, ...
        'fitImage',image_Fit,'fitDiagnostics',fitDiagnostics,'fringeRequested',logical(job.fringeEnabled));
    if isfield(quality,'warningMessages')
        messages=cellstr(string(quality.warningMessages));
        for k=1:numel(messages)
            result.messages{end+1,1}=sprintf('[图像提示] 原子帧%d：%s',ODnum,messages{k});
        end
    end
end
result.outputs=[numAtoms_out; ODsum_mod_out; ODsum_out; noiseOD_out; ...
    count_out; radius_out; SNRGain_out; noiseFR_out];
rowNames={'Number of Atoms';'OD_sum_mod';'OD sum';'Bright BG noise OD'; ...
    'Probe count (ADU)';'Radius (mm)';'Background noise ratio';'Noise_FR'};
result.uncalibratedOutputs=result.outputs;
result.uncalibratedOutputs(1,:)=uncalibratedNumAtoms_out;
result.atomNumberCalibration=calibrationInfo;
result.tableData=[rowNames,num2cell(result.outputs)];
result.columnNames=[{'Name'},arrayfun(@(n) sprintf('Atom %d',n),1:loopLimit,'UniformOutput',false)];
part=tic;
fid=fopen(fullfile(job.processPath,'Output.txt'),'w');
assert(fid>=0,'LivePipeline:Output','Cannot create numeric Output.txt.');
cleanup=onCleanup(@()fclose(fid));
for k=1:loopLimit
    fprintf(fid,'%f %f %f %f %f %f %f %f\n',numAtoms_out(k),ODsum_mod_out(k), ...
        count_out(k),radius_out(k),ODsum_out(k),noiseFR_out(k),SNRGain_out(k),noiseOD_out(k));
end
clear cleanup
if any(cellfun(@(x)x.requested,calibrationInfo))
    calibration=job.odZeroCalibration; uncalibratedOutputs=result.uncalibratedOutputs; %#ok<NASGU>
    save(fullfile(job.processPath,'AtomNumber_calibration.mat'), ...
        'calibration','calibrationInfo','uncalibratedOutputs');
    writeText(fullfile(job.processPath,'AtomNumber_calibration.json'), ...
        jsonencode(struct('calibration',calibration,'perAtom',{calibrationInfo}),PrettyPrint=true));
    fid=fopen(fullfile(job.processPath,'Output_uncalibrated.txt'),'w');
    assert(fid>=0,'LivePipeline:Output','Cannot create uncalibrated numeric output.');
    cleanup=onCleanup(@()fclose(fid));
    for k=1:loopLimit
        fprintf(fid,'%f %f %f %f %f %f %f %f\n',uncalibratedNumAtoms_out(k),ODsum_mod_out(k), ...
            count_out(k),radius_out(k),ODsum_out(k),noiseFR_out(k),SNRGain_out(k),noiseOD_out(k));
    end
    clear cleanup
end
result.timings.output=toc(part);
result.timings.total=toc(total);
result.timings.finishedUTC=utcNow();
result.success=true;
end

function writeText(filename,text)
fid=fopen(filename,'w');
assert(fid>=0,'LivePipeline:Settings','Cannot create frozen Settings.txt.');
cleanup=onCleanup(@()fclose(fid)); %#ok<NASGU>
fprintf(fid,'%s',text);
end

function value=utcNow()
value=char(datetime('now','TimeZone','UTC','Format','yyyy-MM-dd''T''HH:mm:ss.SSS''Z'''));
end
