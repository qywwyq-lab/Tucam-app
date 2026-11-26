function h = renderLiveDiagnosticView(ax, OD, quality, mode, limits, edgeWhitening, showAnnotations)
%RENDERDIAGNOSTICVIEW Display diagnostic pixels without altering quantitative OD.
% h = tucam_app.renderDiagnosticView(ax,OD,quality,mode,limits,edgeWhitening,showAnnotations)
% Modes: 完整诊断OD / 阈值遮罩OD / 探针净计数.
% CData stays double precision; limits affect color mapping only. A separate
% RGB backdrop is grey by default. Optional edgeWhitening makes only low-light
% OD pixels white. Bright but mathematically invalid pixels stay grey. This
% never changes CData and never applies to net probe counts.
% showAnnotations defaults true for saved figures. False removes the axes
% title/colorbar and hides its toolbar for the compact live GUI.
if nargin < 4 || isempty(mode), mode = '完整诊断OD'; end
if nargin < 5 || isempty(limits), limits = [-0.1 0.5]; end
if nargin < 6 || isempty(edgeWhitening), edgeWhitening = false; end
if nargin < 7 || isempty(showAnnotations), showAnnotations = true; end
validateattributes(edgeWhitening,{'logical','numeric'},{'scalar','real','finite'});
if ~ismember(edgeWhitening,[false true])
    error('tucam_snr:DiagnosticEdgeWhitening','edgeWhitening must be logical or 0/1.');
end
validateattributes(showAnnotations,{'logical','numeric'},{'scalar','real','finite'});
if ~ismember(showAnnotations,[false true])
    error('tucam_snr:DiagnosticAnnotations','showAnnotations must be logical or 0/1.');
end
showAnnotations = logical(showAnnotations);
if ~isscalar(ax) || ~isgraphics(ax) || ~isprop(ax,'CLim')
    error('tucam_snr:DiagnosticAxes','A valid axes or UIAxes is required.');
end
if ~isstruct(quality) || ~isscalar(quality)
    error('tucam_snr:DiagnosticQuality','quality must be a scalar structure.');
end
mode = char(string(mode));
diagnosticOnly = isfield(quality,'diagnosticOnly') && ...
    isscalar(quality.diagnosticOnly) && logical(quality.diagnosticOnly);
isProbe = strcmp(mode,'探针净计数');
applyWhiteEdges = logical(edgeWhitening) && ~isProbe;
if isProbe
    if ~isfield(quality,'probeMinusDark')
        error('tucam_snr:DiagnosticProbe','quality.probeMinusDark is required.');
    end
    data = double(quality.probeMinusDark);
    validateattributes(data,{'numeric'},{'real','2d','nonempty'},mfilename,'probeMinusDark');
    showMask = isfinite(data); % Negative net counts remain visible.
    colorLimits = robustLimits(data(showMask));
    colorMap = jet(256);
    titleLines = {'探针净计数'};
    colorbarLabel = 'ADU';
else
    if ~ismember(mode,{'完整诊断OD','阈值遮罩OD'})
        error('tucam_snr:DiagnosticMode','Unknown diagnostic display mode: %s',mode);
    end
    validateattributes(limits,{'numeric'},{'real','vector','numel',2,'finite'});
    colorLimits = double(limits(:).');
    if colorLimits(2) <= colorLimits(1)
        error('tucam_snr:DiagnosticLimits','OD color limits must be increasing.');
    end
    [data,showMask] = diagnosticData(OD,quality,diagnosticOnly);
    if strcmp(mode,'阈值遮罩OD')
        good = requiredMask(quality,'goodIlluminationMask',size(data));
        showMask = showMask & good;
        titleLines = {'阈值遮罩OD','仅充分照亮区域'};
    else
        titleLines = {'完整诊断OD','含低照度像素'};
    end
    if applyWhiteEdges
        good = requiredMask(quality,'goodIlluminationMask',size(data));
        showMask = showMask & good;
        titleLines = {titleLines{1},'边缘留白开'};
    end
    colorMap = jet(256);
    colorbarLabel = 'OD';
end
if diagnosticOnly
    titleLines = {titleLines{1},'低信号，暂停定量'};
    if applyWhiteEdges, titleLines{end+1} = '边缘留白开'; end
end
status = '';
if isfield(quality,'statusMessage') && ~isempty(quality.statusMessage)
    status = char(join(string(quality.statusMessage),'; '));
end

% Reuse the owned images. Replacing image/axes objects on every shot also
% repeatedly rebuilds the UI renderer and its interaction state.
cache=getappdata(ax,'tucamDiagnosticImageCache');
fresh=isempty(cache) || ~isstruct(cache) || ~isfield(cache,'data') || ...
    ~isfield(cache,'backdrop') || ~isgraphics(cache.data,'image') || ...
    ~isgraphics(cache.backdrop,'image');
if fresh
    % First use (or externally cleared axes): remove old contents just once.
    delete(allchild(ax));
    backdrop=image('Parent',ax,'CData',zeros(1,1,3), ...
        'Tag','tucamDiagnosticBackground','HitTest','off','PickableParts','none');
    h=image('Parent',ax,'CData',zeros(1),'CDataMapping','scaled', ...
        'Tag','tucamDiagnosticData','HitTest','off','PickableParts','none');
    cache=struct('backdrop',backdrop,'data',h,'size',[0 0], ...
        'isProbe',~isProbe,'whiteMask',[],'whiteApplied',~applyWhiteEdges, ...
        'annotations',false);
    ax.YDir='reverse'; ax.DataAspectRatio=[1 1 1];
else
    backdrop=cache.backdrop; h=cache.data;
end
[nRows,nCols] = size(data);
backgroundColor = [.6 .6 .6];
if applyWhiteEdges, lowLight=~good; else, lowLight=[]; end
sizeChanged=~isequal(cache.size,[nRows nCols]);
if fresh || sizeChanged || cache.whiteApplied~=applyWhiteEdges || ~isequal(cache.whiteMask,lowLight)
    backgroundRGB = repmat(reshape(backgroundColor,1,1,3),nRows,nCols);
    if applyWhiteEdges
        for channel = 1:3
            plane = backgroundRGB(:,:,channel);
            plane(lowLight) = 1;
            backgroundRGB(:,:,channel) = plane;
        end
    end
    backdrop.CData=backgroundRGB;
    cache.whiteMask=lowLight; cache.whiteApplied=applyWhiteEdges;
end
h.CData=data;
h.AlphaData = double(showMask);
h.AlphaDataMapping = 'none';
h.Visible='on'; backdrop.Visible='on';
h.UserData = struct('displayMode',mode,'diagnosticOnly',diagnosticOnly, ...
    'statusMessage',status,'edgeWhitening',applyWhiteEdges, ...
    'showAnnotations',showAnnotations);
if fresh || cache.isProbe~=isProbe
    colormap(ax,colorMap); cache.isProbe=isProbe;
end
if ~isequal(ax.CLim,colorLimits), ax.CLim=colorLimits; end
ax.Color = backgroundColor;
if sizeChanged
    backdrop.XData=[1 nCols]; backdrop.YData=[1 nRows];
    h.XData=[1 nCols]; h.YData=[1 nRows];
    ax.XLim=[.5 nCols+.5]; ax.YLim=[.5 nRows+.5];
    cache.size=[nRows nCols];
end
ax.Visible = 'off';
if showAnnotations
    t = title(ax,titleLines,'Interpreter','none','Color',[.1 .1 .1],'FontSize',8);
    t.Visible = 'on';
    cb = colorbar(ax);
    cb.Visible = 'on';
    cb.Label.String = colorbarLabel;
    cb.Label.Interpreter = 'none';
    cb.FontSize = 8;
    cb.Label.FontSize = 8;
else
    % Also remove annotations left by an earlier annotated rendering.
    if ~isempty(ax.Title.String), ax.Title.String=''; end
    ax.Title.Visible = 'off';
    if fresh || cache.annotations, colorbar(ax,'off'); end
    if isprop(ax,'Toolbar') && ~isempty(ax.Toolbar) && isvalid(ax.Toolbar)
        ax.Toolbar.Visible = 'off';
    end
end
cache.annotations=showAnnotations;
setappdata(ax,'tucamDiagnosticImageCache',cache);
end

function [data,showMask] = diagnosticData(OD,quality,diagnosticOnly)
hasDiagnostic = isfield(quality,'diagnosticOD') && ~isempty(quality.diagnosticOD);
if hasDiagnostic
    diagnostic = double(quality.diagnosticOD);
    validateattributes(diagnostic,{'numeric'},{'real','2d','nonempty'});
    diagnosticMask = isfinite(diagnostic);
    if isfield(quality,'diagnosticValidMask') && ~isempty(quality.diagnosticValidMask)
        diagnosticMask = diagnosticMask & requiredMask(quality,'diagnosticValidMask',size(diagnostic));
    end
else
    diagnostic = []; diagnosticMask = [];
end
if diagnosticOnly
    if ~hasDiagnostic
        error('tucam_snr:DiagnosticOD','diagnosticOnly requires quality.diagnosticOD.');
    end
    data = diagnostic;
    showMask = diagnosticMask;
    return
end
if isempty(OD)
    if ~hasDiagnostic, error('tucam_snr:DiagnosticOD','No OD image was provided.'); end
    data = diagnostic; showMask = diagnosticMask;
    return
end
data = double(OD);
validateattributes(data,{'numeric'},{'real','2d','nonempty'});
showMask = isfinite(data);
if hasDiagnostic
    if ~isequal(size(data),size(diagnostic))
        error('tucam_snr:DiagnosticSize','OD and diagnosticOD sizes differ.');
    end
    fill = ~showMask & diagnosticMask;
    data(fill) = diagnostic(fill);
    showMask(fill) = true;
end
end

function mask = requiredMask(quality,name,imageSize)
if ~isfield(quality,name) || isempty(quality.(name)) || ...
        ~isequal(size(quality.(name)),imageSize)
    error('tucam_snr:DiagnosticMask','quality.%s must match the image size.',name);
end
mask = quality.(name);
if ~islogical(mask) && ~isnumeric(mask)
    error('tucam_snr:DiagnosticMask','quality.%s must be a logical or numeric mask.',name);
end
mask = isfinite(mask) & mask ~= 0;
end

function limits = robustLimits(values)
% Toolbox-free 1st/99th percentiles; the pixel values themselves are untouched.
if isempty(values), limits = [-1 1]; return; end
values = sort(double(values(:)));
positions = 1 + (numel(values)-1)*[.01 .99];
lower = floor(positions); upper = ceil(positions);
fraction = positions-lower;
limits = (values(lower(:)).*(1-fraction(:)) + values(upper(:)).*fraction(:)).';
if limits(2) <= limits(1)
    padding = max(.5,abs(limits(1))*.01);
    limits = limits(1)+[-padding padding];
end
end

