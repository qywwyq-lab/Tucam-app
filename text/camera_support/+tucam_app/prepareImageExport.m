function prepareImageExport(ax)
% Fit the canvas to the full image; keep low-light white pixels and ROI intact.
tucam_app.cleanImageAxes(ax);
images=findobj(ax,'Type','image');
assert(~isempty(images),'tucam_snr:ImageExport','No image is available to export.');
[rows,cols,~]=size(images(1).CData);
fig=ancestor(ax,'figure');
oldUnits=fig.Units; fig.Units='pixels';
position=fig.Position;
position(3)=max(1,round(position(4)*cols/rows));
fig.Position=position; fig.Units=oldUnits;
fig.PaperPositionMode='auto'; fig.InvertHardcopy='off';
ax.Units='normalized'; ax.Position=[0 0 1 1]; ax.LooseInset=[0 0 0 0];
% Flush the aspect/layout change before FIG/PNG output snapshots it.
% Defer acquisition/UI callbacks while an archive is being written.
drawnow nocallbacks
end
