function cleanImageAxes(ax)
% Remove plot adornments without changing image data, limits or the ROI.
colorbar(ax,'off');
legend(ax,'off');
ax.Title.String='';
ax.Title.Visible='off';
ax.XLabel.String=''; ax.YLabel.String=''; ax.ZLabel.String='';
ax.XTick=[]; ax.YTick=[]; ax.ZTick=[];
ax.Visible='off';
if ~isempty(ax.Toolbar), ax.Toolbar.Visible='off'; end
end
