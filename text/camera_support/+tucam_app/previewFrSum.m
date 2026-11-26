function previewFrSum(app,reload)
%PREVIEWFRSUM Auxiliary archive view, isolated from acquisition and OD/N.
if nargin<2, reload=true; end
ax=app.FRSumAxes;
if reload
    app.FRSumButton.Enable='off';
    cleanup=onCleanup(@()enableButton(app)); %#ok<NASGU>
    app.FRSumStatusLabel.Text='正在读取FR数据…';
    try
        result=tucam_app.sumFRData(app.process_path.Value, ...
            app.FRSumDateEditField.Value,app.FRSumNumbersEditField.Value);
        setappdata(ax,'FRSumPreview',result);
    catch ME
        if isappdata(ax,'FRSumPreview'), rmappdata(ax,'FRSumPreview'); end
        cla(ax); tucam_app.cleanImageAxes(ax); ax.Visible='off';
        app.FRSumStatusLabel.Text=['未累加：',ME.message];
        app.FRSumStatusLabel.Tooltip=ME.message;
        return
    end
else
    if ~isappdata(ax,'FRSumPreview'), return; end
    result=getappdata(ax,'FRSumPreview');
end
limit=double(app.FRSumScaleEditField.Value);
if ~isfinite(limit)||limit<=0
    app.FRSumStatusLabel.Text='累加色标请填有限正数。';
    return
end
cla(ax);
h=imagesc(ax,result.data,[-limit limit]);
h.Tag='FRSumPreviewData'; h.AlphaData=double(result.validMask);
ax.Color=[.75 .75 .75]; colormap(ax,jet(256)); axis(ax,'image');
xlim(ax,[.5 size(result.data,2)+.5]); ylim(ax,[.5 size(result.data,1)+.5]);
tucam_app.cleanImageAxes(ax);
caption=sprintf('%d组FR之和 · 辅助预览',result.count);
if ~isempty(result.skipped), caption=sprintf('%s\n跳过%d组（悬停查看）',caption,numel(result.skipped)); end
app.FRSumStatusLabel.Text=caption;
details={['日期：',result.date],['实际编号：',strjoin(cellstr(string(result.includedNumbers)),',')], ...
    '逐像素直接相加；保留负值；非有限像素取共同有效区域。', ...
    '没有平均、平滑、配准或基线扣除；不用于OD和原子数计算。', ...
    '色标±仅影响此图的颜色显示。'};
if ~isempty(result.skipped), details=[details {'跳过：'} result.skipped]; end
if ~isempty(result.notes), details=[details {'备注：'} result.notes]; end
app.FRSumStatusLabel.Tooltip=strjoin(details,newline);
if isprop(ax,'Tooltip')
    ax.Tooltip=sprintf('%s\n实际累加%d组；仅辅助观察，不代表单次原子信号。', ...
        result.date,result.count);
end
end

function enableButton(app)
try
    if isvalid(app)&&isvalid(app.FRSumButton), app.FRSumButton.Enable='on'; end
catch
end
end
