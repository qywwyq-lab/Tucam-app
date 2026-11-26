function [OD, qc] = absorptionCore(folder, atomIndex, nAtom, nLight, roi, useFringe, opts)
% Dark-subtracted absorption OD in camera ADU. ROI=[xmin xmax ymin ymax].
% Quantitative OD uses the all-reference mask. Weak-light output is explicitly
% tagged first-pair diagnostics; nonpositive pairs stay NaN, without smoothing.
% The atom exclusion ROI must enclose the entire cloud (including its wings).
if nargin < 7, opts = tucam_app.options; end
if ~isfield(opts,'MinSignalADU'), opts.MinSignalADU = 1; end
if ~isfield(opts,'DarkSigmaFactor'), opts.DarkSigmaFactor = 3; end
if ~isfield(opts,'FitMinProbeADU'), opts.FitMinProbeADU = 500; end
if ~isfield(opts,'SaturationADU'), opts.SaturationADU = Inf; end
if ~isfield(opts,'FringeMethod'), opts.FringeMethod = 'legacy'; end
if ~isfield(opts,'NormalizePower'), opts.NormalizePower = false; end
fringeMethod = validatestring(opts.FringeMethod,{'legacy','pca'});
validateattributes(opts.NormalizePower,{'logical','numeric'},{'scalar','real','finite'});
assert(ismember(opts.NormalizePower,[0 1]),'Absorption:NormalizePower','NormalizePower must be logical.');
validateattributes(nAtom,{'numeric'},{'scalar','integer','positive'});
validateattributes(nLight,{'numeric'},{'scalar','integer','positive'});
validateattributes(atomIndex,{'numeric'},{'scalar','integer','>=',1,'<=',nAtom});
expected = nAtom+nLight+1;
Araw = readmono(fullfile(folder,sprintf('%d.tif',atomIndex)));
D = readmono(fullfile(folder,sprintf('%d.tif',expected)));
[M,N] = size(Araw);
assert(isequal(size(D),[M N]),'Absorption:Size','Dark frame size mismatch.');
assert(isnumeric(roi) && isreal(roi) && isvector(roi) && numel(roi)==4 && ...
    all(isfinite(roi(:))),'Absorption:ROI','ROI must be a finite real numeric four-element vector.');
roiRequested = double(roi(:)');
roi = [sort(roiRequested(1:2)),sort(roiRequested(3:4))];
roi = round(roi); roi([1 2]) = min(N,max(1,roi([1 2])));
roi([3 4]) = min(M,max(1,roi([3 4])));
roiAdjusted = ~isequal(roi,roiRequested);
roiWidth = roi(2)-roi(1)+1; roiHeight = roi(4)-roi(3)+1;
minimumROIExtent = 3;
roiTooSmall = roiWidth<minimumROIExtent || roiHeight<minimumROIExtent;
roiAdjustmentMessage = '';
if roiAdjusted
    roiAdjustmentMessage = sprintf(['ROI请求 [%.6g %.6g %.6g %.6g] 已排序、取整或截断为 ' ...
        '[%d %d %d %d]；仅显示诊断OD，请确认ROI包含整朵云。'],roiRequested,roi);
end
signal = false(M,N); signal(roi(3):roi(4),roi(1):roi(2)) = true;
A = Araw-D;
L = zeros(M,N,nLight);
rawSat = Araw >= opts.SaturationADU | D >= opts.SaturationADU;
for k=1:nLight
    raw = readmono(fullfile(folder,sprintf('%d.tif',nAtom+k)));
    assert(isequal(size(raw),[M N]),'Absorption:Size','Probe frame size mismatch.');
    L(:,:,k) = raw-D;
    rawSat = rawSat | raw >= opts.SaturationADU;
end
% Robust spatial estimate; not a calibrated temporal read-noise measurement.
delta = diff(D,1,2); delta = delta(:); center = median(delta);
darkSigma = median(abs(delta-center))/(0.674489750196082*sqrt(2));
floorADU = max(opts.MinSignalADU,opts.DarkSigmaFactor*darkSigma);
valid = A>floorADU & all(L>floorADU,3) & ~rawSat;
% Probe-only criterion: do not exclude a real absorbing cloud by atom counts.
goodIllumination = all(L>=opts.FitMinProbeADU,3) & ~rawSat;
background = valid & goodIllumination & ~signal;
backgroundCount = nnz(background);
quantitativeReady = backgroundCount>=100 && ~roiAdjusted && ~roiTooSmall;
normalizationApplied = quantitativeReady && logical(opts.NormalizePower) && ...
    ~(useFringe && strcmp(fringeMethod,'legacy'));
% A weak or absent probe is a useful adjustment diagnostic, not a malformed
% acquisition. Keep that image separate from the all-reference quantitative
% mask: only positive, finite atom/first-probe dark-subtracted pairs can enter
% a diagnostic logarithm. Nonpositive counts remain missing, never clamped.
probeFirst = L(:,:,1);
diagnosticValid = isfinite(A) & isfinite(probeFirst) & A>0 & probeFirst>0;
logA = zeros(M,N); logA(valid) = log(A(valid));
logL = zeros(M,N,nLight);
for k=1:nLight
    temp = L(:,:,k); out = zeros(M,N); out(valid) = log(temp(valid));
    logL(:,:,k) = out;
end
% A scalar power normalization from atom-free pixels only.
first = logL(:,:,1);
offset = 0;
if normalizationApplied
    offset = median(logA(background)-first(background));
end
baseline = first+offset-logA;
diagnosticOD = nan(M,N);
diagnosticOD(diagnosticValid) = log(probeFirst(diagnosticValid))-log(A(diagnosticValid))+offset;
OD = nan(M,N);
if quantitativeReady
    OD(valid) = baseline(valid);
else
    OD = diagnosticOD;
end
qc = struct('processingVersion','2026-10-20-legacy-default', ...
    'processingMethod','dark-subtracted-log-ratio','fringeMethod',fringeMethod, ...
    'fringeRequested',logical(useFringe),'powerNormalizationApplied',normalizationApplied, ...
    'quantitativeReady',quantitativeReady, ...
    'processingImplementation',mfilename('fullpath'),'roi',roi,'expectedFrames',expected,'darkSpatialSigmaADU',darkSigma, ...
    'roiRequested',roiRequested,'roiAdjusted',roiAdjusted,'roiTooSmall',roiTooSmall, ...
    'roiAdjustmentMessage',roiAdjustmentMessage,'minimumROIExtent',minimumROIExtent, ...
    'minSignalADU',floorADU,'validFraction',nnz(valid)/numel(valid), ...
    'validROIFraction',nnz(valid & signal)/nnz(signal), ...
    'goodIlluminationROIFraction',nnz(goodIllumination & signal)/nnz(signal), ...
    'fitMinProbeADU',opts.FitMinProbeADU, ...
    'powerScale',exp(offset),'fringeAccepted',false,'selectedRank',0, ...
    'heldoutGain',NaN,'heldoutNoiseBefore',NaN,'heldoutNoiseAfter',NaN, ...
    'backgroundGain',NaN,'backgroundNoiseBeforeOD',NaN, ...
    'diagnosticOnly',~quantitativeReady,'normalizationApplied',normalizationApplied, ...
    'backgroundCount',backgroundCount,'diagnosticOD',diagnosticOD, ...
    'diagnosticValidMask',diagnosticValid,'probeMinusDark',probeFirst, ...
    'positivePairFraction',nnz(diagnosticValid)/numel(diagnosticValid), ...
    'positivePairROIFraction',nnz(diagnosticValid & signal)/nnz(signal), ...
    'nonpositiveAtomCount',nnz(A<=0),'nonpositiveFirstProbeCount',nnz(probeFirst<=0), ...
    'firstProbeDarkSubMedianADU',median(probeFirst(:)), ...
    'firstProbeROIDarkSubMedianADU',median(probeFirst(signal)), ...
    'saturationThresholdADU',opts.SaturationADU,'saturationCalibrated',isfinite(opts.SaturationADU));
if normalizationApplied, qc.processingMethod='power-normalized-log-ratio'; end
diagnosticBackground = diagnosticValid & ~signal;
qc.diagnosticBackgroundNoiseOD = NaN;
if nnz(diagnosticBackground)>=2
    qc.diagnosticBackgroundNoiseOD = std(diagnosticOD(diagnosticBackground),0);
end
warningMessages = {}; diagnosticReasons = {};
if roiAdjusted
    warningMessages{end+1} = roiAdjustmentMessage;
    diagnosticReasons{end+1} = 'ROI坐标已修正';
end
if roiTooSmall
    warningMessages{end+1} = sprintf(['ROI仅 %d×%d 像素，小于每轴%d像素的保守计算门限，' ...
        '仅显示诊断OD。该门限不能判断云尺寸，请确认ROI包含整朵云。'], ...
        roiWidth,roiHeight,minimumROIExtent);
    diagnosticReasons{end+1} = 'ROI过小';
end
if backgroundCount<100
    warningMessages{end+1} = sprintf(['ROI外可靠亮背景仅%d像素（不足100），无法可靠重建条纹或定量；' ...
        '请检查ROI与探针强度，当前OD仅供调节参考。'],backgroundCount);
    diagnosticReasons{end+1} = 'ROI外可靠亮背景不足';
end
if qc.validROIFraction<0.95
    warningMessages{end+1} = sprintf(['ROI内暗减计数满足定量有效条件的像素仅%.1f%%；' ...
        '请检查曝光、探针强度和ROI，不能保证该ROI的定量结果。'],100*qc.validROIFraction);
end
if qc.goodIlluminationROIFraction<0.95
    warningMessages{end+1} = sprintf(['ROI内所有参考探针均达到暂定%.1f ADU门限的像素仅%.1f%%；' ...
        '请检查照明，暂定门限不代表相机物理极限。'], ...
        opts.FitMinProbeADU,100*qc.goodIlluminationROIFraction);
end
qc.warningMessages = warningMessages;
if quantitativeReady
    qc.statusMessage = sprintf(['亮背景像素 %d；首探针净中位 %.2f ADU；原子/首探针正值对 %.1f%%。' ...
        '请确认ROI包含整朵云。'],backgroundCount,qc.firstProbeDarkSubMedianADU,100*qc.positivePairFraction);
else
    qc.statusMessage = sprintf(['仅作诊断OD：%s，未做功率归一化或条纹重建，不可用于原子数定量。' ...
        '亮背景像素 %d；首探针净中位 %.2f ADU；正值对 %.1f%%。请确认ROI包含整朵云。'], ...
        strjoin(diagnosticReasons,'；'),backgroundCount,qc.firstProbeDarkSubMedianADU,100*qc.positivePairFraction);
end
if useFringe && quantitativeReady && strcmp(fringeMethod,'legacy')
    % Preserve the original fitting domain and arithmetic. The reliable mask
    % is applied only to the returned OD, never silently substituted in the fit.
    [candidate,legacyModel] = tucam_app.legacyFringe(A,L,roi);
    qc.legacyModel = legacyModel;
    if all(isfinite(candidate(valid))) && legacyModel.finiteCoefficients
        OD(valid) = candidate(valid);
        qc.fringeAccepted = true;
        qc.processingMethod = 'legacy-log-reference';
        % The old reconstruction has no separate scalar power normalization.
        qc.normalizationApplied = false;
        qc.powerNormalizationApplied = false;
        qc.powerScale = 1;
    else
        qc.warningMessages{end+1} = '原条纹重建未得到有限结果，已保留直接OD。';
    end
elseif useFringe && nLight>=2 && quantitativeReady && strcmp(fringeMethod,'pca')
    % Log-reference PCA with truncated rank and spatially held-out background.
    % The validation pixels and ALL atom-ROI pixels are excluded from fitting.
    ids = find(valid); bg = background(ids);
    data = reshape(logL,[],nLight); data = data(ids,:);
    mu = mean(data,2); B = data-mu;
    target = logA(ids)-mu;
    [yy,xx] = ind2sub([M N],ids);
    partition=mod(floor((xx-1)/16)+floor((yy-1)/16),5);
    test=bg & partition==0;
    validation=bg & partition==1;
    train=bg & partition>=2;
    if nnz(train)>=100 && nnz(validation)>=100 && nnz(test)>=100
        % Bound matrix decomposition cost while spanning the full background.
        trainIds = find(train);
        trainIds = trainIds(1:max(1,ceil(numel(trainIds)/40000)):end);
        [~,S,V] = svd(B(trainIds,:),'econ');
        sv = diag(S); maxRank = min([12,nLight-1,nnz(sv>max(sv)*1e-6)]);
        ranks = unique([0 1 2 4 6 8 maxRank]); ranks = ranks(ranks<=maxRank);
        rawNoise = std(baseline(ids(validation)),0);
        bestNoise = Inf; bestRank = 0; bestPrediction = [];
        for rank = ranks
            U = B*V(:,1:rank);
            if rank>0, U = U./max(sv(1:rank)',eps); end
            X = [ones(numel(ids),1),U];
            coeff = fitridge(X(trainIds,:),target(trainIds));
            pred = mu+X*coeff;
            residual = pred(validation)-logA(ids(validation));
            score = std(residual,0);
            if score<bestNoise
                bestNoise = score; bestRank = rank; bestPrediction = pred;
            end
        end
        if bestNoise<0.98*rawNoise && all(isfinite(bestPrediction))
            U = B*V(:,1:bestRank);
            if bestRank>0, U = U./max(sv(1:bestRank)',eps); end
            X = [ones(numel(ids),1),U];
            % Final model uses train+validation, never the independent test.
            fit=bg & ~test;
            coeff = fitridge(X(fit,:),target(fit));
            final=mu+X*coeff-logA(ids);
            qc.heldoutNoiseBefore=std(baseline(ids(test)),0);
            qc.heldoutNoiseAfter=std(final(test),0);
            qc.heldoutGain=qc.heldoutNoiseBefore/max(qc.heldoutNoiseAfter,eps);
            if qc.heldoutGain>1/0.98
                OD(ids)=final;
                qc.fringeAccepted=true; qc.selectedRank=bestRank;
                qc.processingMethod='pca-log-reference';
            end
        end
    end
end
qc.noiseOD = NaN;
if quantitativeReady
    qc.noiseOD = std(OD(background),0);
    qc.backgroundNoiseBeforeOD = std(baseline(background),0);
    qc.backgroundGain = qc.backgroundNoiseBeforeOD/max(qc.noiseOD,eps);
end
qc.allValidBackgroundNoiseOD = std(OD(valid & ~signal),0);
qc.backgroundMeanOD = mean(OD(background));
if quantitativeReady
    qc.countPerPixelADU = mean(probeFirst(valid & signal));
else
    qc.countPerPixelADU = mean(probeFirst(signal));
end
qc.probeROIMedianADU = median(probeFirst(signal));
qc.validMask = valid;
qc.goodIlluminationMask = goodIllumination;
if ~qc.diagnosticOnly
    qc.statusMessage = sprintf('%s 处理：%s；单独功率归一化：%d。', ...
        qc.statusMessage,qc.processingMethod,qc.powerNormalizationApplied);
end
if min(qc.validROIFraction,qc.goodIlluminationROIFraction)<0.95
    warning('Absorption:LowIllumination', ...
        'Atom ROI: %.1f%% mathematically valid; %.1f%% above provisional probe threshold; check illumination.', ...
        100*qc.validROIFraction,100*qc.goodIlluminationROIFraction);
end
end

function p = fitridge(X,y)
% Small ridge penalty on PCA weights; never penalize the power offset.
penalty = 1e-3*eye(size(X,2)); penalty(1,1)=0;
p = (X'*X+penalty)\(X'*y);
end

function a = readmono(path)
assert(isfile(path),'Absorption:MissingFrame','Missing frame: %s',path);
a = imread(path);
assert(ismatrix(a),'Absorption:NotMono','Expected monochrome camera data: %s',path);
a = double(a);
end
