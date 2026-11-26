function timings = archiveSavedResult(job,result)
% Ordinary-figure export from a frozen result. Never reads App or SDK state.
% Numerical outputs have already been committed before this function runs.
timings=struct('enabled',logical(job.saveFigures),'total',0,'rawFigure',0, ...
    'fringeFigure',0,'diagnosticPNG',0,'fitFigure',0);
if ~job.saveFigures || isempty(result.plots), return; end
total=tic; item=result.plots{1};
f=figure('Visible','off','Color',[.6 .6 .6]); cleanup=onCleanup(@()closeSafe(f)); %#ok<NASGU>
ax=axes(f); limits=double(job.colorLimits); options=job.displayOptions;
part=tic;
drawView(ax,item.raw,item.quality,limits,true,options);
tucam_app.prepareImageExport(ax);
tucam_app.saveVisibleFigure(f,fullfile(job.processPath,'OD_with_ROI.fig'));
print(f,fullfile(job.processPath,'OD_with_ROI.png'),'-dpng','-r200');
timings.rawFigure=toc(part);
if item.fringeRequested
    part=tic;
    drawView(ax,item.processed,item.quality,limits,false,options);
    tucam_app.prepareImageExport(ax);
    tucam_app.saveVisibleFigure(f,fullfile(job.processPath,'OD_FR.fig'));
    print(f,fullfile(job.processPath,'OD_FR.png'),'-dpng','-r200');
    timings.fringeFigure=toc(part);
end
part=tic;
% Export axes are private to this worker. Clear overlays left by the raw
% image before the annotation-free diagnostic image is rendered.
cla(ax);
tucam_app.renderDiagnosticView(ax,item.raw,item.quality,'完整诊断OD',limits,false,false);
tucam_app.prepareImageExport(ax);
print(f,fullfile(job.processPath,'OD_diagnostic_full.png'),'-dpng','-r200');
timings.diagnosticPNG=toc(part);
if job.fitEnabled && ~isempty(item.fitImage)
    part=tic; archiveFit(item.fitImage,job.processPath); timings.fitFigure=toc(part);
end
timings.total=toc(total);
end

function drawView(ax,OD,quality,limits,showROI,options)
% Live UI uses cached handles, but a worker export must start with no old
% overlays. renderDiagnosticView detects the deleted cache and rebuilds it.
cla(ax);
tucam_app.renderDiagnosticView(ax,OD,quality,options.displayMode,limits,options.edgeWhiteningRequested,false);
if showROI
    r=quality.roi;
    rectangle(ax,'Position',[r(1)-.5 r(3)-.5 r(2)-r(1)+1 r(4)-r(3)+1], ...
        'EdgeColor',[1 .8 0],'LineWidth',.8,'Tag','AtomExclusionROI');
end
end

function archiveFit(imageFit,folder)
f=figure('Visible','off'); cleanup=onCleanup(@()closeSafe(f)); %#ok<NASGU>
[rows,cols]=size(imageFit); ax=axes(f);
imagesc(ax,[1 cols],[1 rows],imageFit); axis(ax,'image');
xlim(ax,[.5 cols+.5]); ylim(ax,[.5 rows+.5]);
colormap(ax,jet(256)); tucam_app.prepareImageExport(ax);
tucam_app.saveVisibleFigure(f,fullfile(folder,'OD_fit_2D.fig'));
limits=ax.CLim; map=colormap(ax); count=size(map,1);
indices=fix((double(imageFit)-limits(1))/diff(limits)*count)+1;
indices(isnan(indices))=1; indices=min(count,max(1,indices));
imwrite(ind2rgb(indices,map),fullfile(folder,'OD_fit_2D.png'));
end

function closeSafe(fig)
if isgraphics(fig), close(fig); end
end
