%% 相机参数扫描：修改这一节，然后运行本脚本（不启动UI）
% E:\data\processdata\日期\组号\Output.txt；当前相机每张原子图8列。
% 不执行clear/close all。原始结果、单组误差、权重、平均值都保留在工作区。
data_root = 'E:\data';
date = '2026-11-16';
first_group =369;
last_group = 384;
run_step = 1;
atom_index = 1;                  % 每组中第几张原子图，从1开始，不跳过第一张
x_values = -2:0.2:1;         % 起点:步长:终点；也可直接填不等间距数组
x_label = 'SHIMMING A (v)';
repeats = 1;
repeat_order = 'point';          % point：每点连拍；cycle：整轮扫描重复
plot_columns = [1];            % 1原子数,2扣背景OD积分,3探测光计数,4半径mm,
                                % 5OD积分,6NoiseFR,7SNRGain,8NoiseOD
manual_exclude = [];            % 额外手动排除的组号；N非有限或<=0已自动整组排除
near_zero_fraction = 0.1;        % 同一点N偏低仅提示，绝不自动去掉；0关闭低值提示
diagnostic_period = 3;          % 查看每几组的哪个采集相位常缺结果；不是自动判空
manual_sigma = [];              % []读相机误差；真实1sigma标量/逐组向量覆盖主指标
% 二维扫描时填写y_values；留空就是一维，默认第二参数先变，与参考例子一致。
y_values = [];
y_label = 'Second parameter';
fast_axis = 'y';                % 二维先变的参数：x或y
% 不自动拟合扫描数据。可填自己的函数和参数，在均值图上叠加：
fit_function = [];              % 例：@(p,x) p(1)*exp(-((x-p(2))/p(3)).^2)+p(4)
fit_parameters = [];           % 例：[30000,2.55,0.08,1000]
make_plots = true;
use_plot_style = true;          % 同目录的原版Plot.m负责样式；没有它也可以运行
save_results = true;            % 自动保存MAT/CSV/PNG/FIG；不保存时改false
output_folder = 'E:\data\分析结果'; % 保存根目录；自动按日期/起止组号分文件夹

%% 可选批量调用接口；日常只改上面参数，camera_config可以不存在
if exist('camera_config','var') && isstruct(camera_config)
    fprintf('Using workspace camera_config overrides; clear camera_config to use only the parameters above.\n');
    ca_keys={'data_root','date','first','last','run_step','atom_index','x_values','x_label', ...
        'repeats','repeat_order','plot_columns','manual_exclude','near_zero_fraction', ...
        'diagnostic_period','manual_sigma','y_values','y_label','fast_axis', ...
        'fit_function','fit_parameters','make_plots','use_plot_style','save_results','output_folder'};
    ca_values={data_root,date,first_group,last_group,run_step,atom_index,x_values,x_label, ...
        repeats,repeat_order,plot_columns,manual_exclude,near_zero_fraction, ...
        diagnostic_period,manual_sigma,y_values,y_label,fast_axis, ...
        fit_function,fit_parameters,make_plots,use_plot_style,save_results,output_folder};
    for ca_k=1:numel(ca_keys)
        if isfield(camera_config,ca_keys{ca_k}), ca_values{ca_k}=camera_config.(ca_keys{ca_k}); end
    end
    [data_root,date,first_group,last_group,run_step,atom_index,x_values,x_label, ...
        repeats,repeat_order,plot_columns,manual_exclude,near_zero_fraction, ...
        diagnostic_period,manual_sigma,y_values,y_label,fast_axis, ...
        fit_function,fit_parameters,make_plots,use_plot_style,save_results,output_folder]=ca_values{:};
end

%% 读取：每个计划组号都保留；缺结果不会使后续参数错位
is_2d=~isempty(y_values);
assert(isnumeric(x_values)&&isreal(x_values)&&isvector(x_values)&&~isempty(x_values)&& ...
    all(isfinite(x_values))&&numel(unique(x_values))==numel(x_values), ...
    'x_values must contain distinct finite parameter values.');
if is_2d
    assert(isnumeric(y_values)&&isreal(y_values)&&isvector(y_values)&&all(isfinite(y_values))&& ...
        numel(unique(y_values))==numel(y_values),'y_values must contain distinct finite parameter values.');
    assert(ismember(fast_axis,{'x','y'}),'fast_axis must be x or y');
    if strcmp(fast_axis,'y')
        [point_y,point_x]=ndgrid(y_values,x_values);
    else
        [point_x,point_y]=ndgrid(x_values,y_values);
    end
    point_x=point_x(:); point_y=point_y(:); point_axis=(1:numel(point_x))';
else
    point_x=x_values(:); point_y=nan(size(point_x)); point_axis=x_values;
end
assert(~isempty(plot_columns)&&all(ismember(plot_columns,1:8)),'plot_columns must select camera columns 1..8');
[raw_data,processed_data,problem_files,all_camera_results,all_statistics]=ca_read_average( ...
    data_root,date,first_group,last_group,run_step,atom_index,point_axis,repeats, ...
    repeat_order,manual_exclude,near_zero_fraction,manual_sigma,plot_columns(1));
raw_data.x_value=point_x(raw_data.param_index);
raw_data.y_value=point_y(raw_data.param_index);
processed_data.x_value=point_x; processed_data.y_value=point_y;
problem_files.x_value=point_x(raw_data.param_index(ismember(raw_data.run_id,problem_files.run_id)));
problem_groups=problem_files.run_id;
no_atom_groups=raw_data.run_id(raw_data.no_atoms);
excluded_groups=raw_data.run_id(raw_data.excluded);
excluded_files=raw_data(raw_data.excluded,{'run_id','atom_number','no_atoms','manual_excluded','reason'});
nonfinite_groups=raw_data.run_id(~isfinite(raw_data.atom_number));
missing_groups=no_atom_groups;
problem_intervals=diff(missing_groups); % 看间隔可核对“每几组空一组”，不据此自动删点
[phase_summary,repeat_summary,period_summary,gap_summary,excluded_runs]=ca_report(raw_data,diagnostic_period);
fprintf('\nExcluded/flagged groups and reasons (see used/excluded columns):\n'); disp(problem_files);

%% 工作区核对：原始8列、每组8项误差/权重、各点8项均值/errorbar
all_processed_data=table(point_x,point_y,'VariableNames',{'x_value','y_value'});
for ca_k=1:8
    ca_name=all_statistics.names{ca_k};
    all_processed_data.([ca_name '_mean'])=all_statistics.mean(:,ca_k);
    all_processed_data.([ca_name '_sem'])=all_statistics.sem(:,ca_k);
    all_processed_data.([ca_name '_n_used'])=all_statistics.n_used(:,ca_k);
end
raw_error=all_statistics.raw_sigma; raw_weights=all_statistics.weights;
x_mean=processed_data.x_value; y_mean=processed_data.mean; y_error=processed_data.sem;
% MATLAB Curve Fitter导入这些变量；weight是归一化1/errorbar^2，不是errorbar本身。
fit_keep=isfinite(x_mean)&isfinite(y_mean)&isfinite(y_error)&y_error>0;
if is_2d, fit_keep(:)=false; end % 二维不能把不同Y切片混成一条一维拟合曲线
fit_x=x_mean(fit_keep); fit_y=y_mean(fit_keep); fit_error=y_error(fit_keep);
fit_weights=zeros(size(fit_error));
if ~isempty(fit_error)
    fit_weights=(min(fit_error)./fit_error).^2; fit_weights=fit_weights/sum(fit_weights);
end
fprintf('Main metric: %s. Mean methods: %s\n',all_statistics.names{plot_columns(1)}, ...
    strjoin(unique(processed_data.method),', '));

%% 作图：改下面的plot/errorbar/标签即可改画法
% 改plot_columns首指标后，请重跑读取和工作区核对两节（或整个脚本），同步fit_*与processed_data。
metric_labels={'Atom number','OD sum modified','Probe count per pixel','Radius (mm)', ...
    'OD sum','Noise FR','SNR gain','Noise OD'};
scan_figures=gobjects(0); x_grid=[]; y_grid=[]; mean_grid=[]; error_grid=[];
if is_2d
    [x_grid,y_grid]=meshgrid(x_values,y_values);
    [~,grid_ix]=ismember(point_x,x_values); [~,grid_iy]=ismember(point_y,y_values);
    grid_indices=sub2ind(size(x_grid),grid_iy,grid_ix);
    mean_grid=nan(size(x_grid)); error_grid=mean_grid;
    mean_grid(grid_indices)=all_statistics.mean(:,plot_columns(1));
    error_grid(grid_indices)=all_statistics.sem(:,plot_columns(1));
end
if make_plots
    for ca_col=plot_columns(:)'
        ca_fig=figure('Color','w','Name',metric_labels{ca_col}); ca_ax=axes(ca_fig); hold(ca_ax,'on');
        if ~is_2d
            shown=~raw_data.excluded;
            scatter(ca_ax,raw_data.x_value(shown),all_camera_results(shown,ca_col),20,[.7 .7 .7], ...
                'filled','DisplayName','Camera results');
            if any(raw_data.excluded & isfinite(all_camera_results(:,ca_col)))
                scatter(ca_ax,raw_data.x_value(~shown),all_camera_results(~shown,ca_col),30,[.8 .2 .2], ...
                    'x','DisplayName','Excluded groups');
            end
            plot(ca_ax,point_x,all_statistics.mean(:,ca_col),'o','Color',[0 .35 .7], ...
                'MarkerFaceColor',[0 .35 .7],'DisplayName','Mean and errorbar');
            errorbar(ca_ax,point_x,all_statistics.mean(:,ca_col),all_statistics.sem(:,ca_col), ...
                'LineStyle','none','Color',[0 .35 .7],'CapSize',6,'HandleVisibility','off');
            if ~isempty(fit_function)&&ca_col==plot_columns(1)
                ca_fit_x=linspace(min(point_x),max(point_x),400)';
                plot(ca_ax,ca_fit_x,fit_function(fit_parameters,ca_fit_x),'-', ...
                    'LineWidth',1.5,'DisplayName','User function');
            end
            xlabel(ca_ax,x_label,'Interpreter','none'); ylabel(ca_ax,metric_labels{ca_col});
            %legend(ca_ax,'Location','best');
        else
            plot_mean_grid=nan(size(x_grid)); plot_mean_grid(grid_indices)=all_statistics.mean(:,ca_col);
            ca_bars=bar3(ca_ax,plot_mean_grid,1); % 与参考plot_data的二维比较相同
            for ca_b=1:numel(ca_bars), ca_bars(ca_b).CData=ca_bars(ca_b).ZData; ca_bars(ca_b).FaceColor='interp'; end
            view(ca_ax,0,90); colorbar(ca_ax);
            xticks(ca_ax,1:numel(x_values)); xticklabels(ca_ax,string(x_values));
            yticks(ca_ax,1:numel(y_values)); yticklabels(ca_ax,string(y_values));
            xlabel(ca_ax,x_label,'Interpreter','none'); ylabel(ca_ax,y_label,'Interpreter','none');
        end
        grid(ca_ax,'on'); box(ca_ax,'on'); set(ca_ax,'FontName','Times New Roman','FontSize',16);
        title(ca_ax,sprintf('%s | groups %d-%d | %s',date,first_group,last_group,metric_labels{ca_col}),'Interpreter','none');
        if use_plot_style&&exist('Plot','file')==2
            plot_style=Plot(ca_fig,true); plot_style.FontName='Times New Roman'; plot_style.FontSize=16;
        end
        scan_figures(end+1)=ca_fig; %#ok<SAGROW>
    end
end
% 拟合可完全自行决定：命令行输入curveFitter，选工作区fit_x/fit_y及fit_weights。
% 或直接在上方fit_function填自己的曲线；本脚本不自动打开任何App。

%% 可选保存；不修改E:\data中的原文件
if save_results
    result_folder=fullfile(output_folder,char(date),sprintf('%d-%d',first_group,last_group));
    if ~isfolder(result_folder), mkdir(result_folder); end
    result_index=1;
    result_name=fullfile(result_folder,sprintf('scan_%03d',result_index));
    while ~isempty(dir([result_name '.*'])) || ~isempty(dir([result_name '_*']))
        result_index=result_index+1;
        result_name=fullfile(result_folder,sprintf('scan_%03d',result_index));
    end
    save([result_name '.mat'],'raw_data','processed_data','all_processed_data','all_camera_results', ...
        'all_statistics','problem_files','excluded_files','no_atom_groups','excluded_groups', ...
        'phase_summary','repeat_summary','period_summary','gap_summary','excluded_runs','fit_x','fit_y','fit_error','fit_weights', ...
        'x_values','y_values','repeats','repeat_order','plot_columns','manual_exclude','fit_function','fit_parameters', ...
        'date','first_group','last_group','run_step','atom_index','result_folder','result_index');
    writetable(removevars(raw_data,'camera_output'),[result_name '_raw.csv']);
    writetable(all_processed_data,[result_name '_mean.csv']); writetable(problem_files,[result_name '_problems.csv']);
    writetable(excluded_files,[result_name '_excluded.csv']); writetable(period_summary,[result_name '_periods.csv']);
    for ca_k=1:numel(scan_figures)
        exportgraphics(scan_figures(ca_k),[result_name '_' num2str(plot_columns(ca_k)) '.png'],'Resolution',300);
        savefig(scan_figures(ca_k),[result_name '_' num2str(plot_columns(ca_k)) '.fig']);
    end
    fprintf('Results saved: %s\n',result_name);
end

% Local functions follow. The script does not depend on the former UI folder.
function [raw_data,processed_data,problem_files,all_camera_results,all_statistics] = ...
    ca_read_average(data_root,date,first,last,run_step,atom_index,axis_values, ...
    repeats,repeat_order,manual_exclude,near_zero_fraction,manual_sigma,metric_index)
% Local reader/statistics shared by the two independent scripts.
names={'atom_number','od_sum_mod','count_per_pixel','radius_mm', ...
    'od_sum','noise_fr','snr_gain','noise_od'};
run_id=(first:run_step:last)'; n=numel(run_id); np=numel(axis_values);
assert(run_step>0 && ~isempty(run_id) && run_id(end)==last, ...
    'Group range must reach last exactly with a positive run_step.');
assert(repeats>=1 && repeats==fix(repeats) && n==np*repeats, ...
    'Selected %d groups; %d parameter points x %d repeats require %d groups.',n,np,repeats,np*repeats);
assert(atom_index>=1 && atom_index==fix(atom_index),'atom_index must be a positive integer.');
assert(ismember(repeat_order,{'point','cycle'}),'repeat_order must be point or cycle.');
if strcmp(repeat_order,'point')
    param_index=repelem((1:np)',repeats); repeat_id=repmat((1:repeats)',np,1);
else
    param_index=repmat((1:np)',repeats,1); repeat_id=repelem((1:repeats)',np);
end
x_value=reshape(axis_values(param_index),[],1);
all_camera_results=nan(n,8); sigma_all=nan(n,8);
sigma_source=repmat("no independent camera sigma",n,8);
read_ok=false(n,1); source_file=strings(n,1); reason=strings(n,1); camera_output=cell(n,1);
for i=1:n
    folder=fullfile(data_root,'processdata',char(date),sprintf('%d',run_id(i)));
    file=fullfile(folder,'Output.txt'); source_file(i)=string(file);
    try
        assert(isfile(file),'Output.txt not found');
        tokens=regexp(strtrim(fileread(file)),'[,\s]+','split'); values=str2double(tokens);
        valid_nan=~cellfun('isempty',regexpi(tokens,'^[+-]?nan$','once'));
        assert(~any(isnan(values)&~valid_nan),'Nonnumeric text in Output.txt');
        camera_output{i}=values(:); % all images/values are retained, without overwriting the file
        assert(numel(values)>=8*atom_index,'Requested atom image has fewer than 8 result columns');
        all_camera_results(i,:)=values((atom_index-1)*8+(1:8)); read_ok(i)=true;
        [sigma_all(i,:),sigma_source(i,:)]=ca_camera_sigma(folder,atom_index,all_camera_results(i,:));
    catch e
        reason(i)="Read problem: "+string(e.message);
    end
end
if ~isempty(manual_sigma)
    if isscalar(manual_sigma), sigma_all(:,metric_index)=manual_sigma;
    elseif isvector(manual_sigma)&&numel(manual_sigma)==n
        sigma_all(:,metric_index)=manual_sigma(:);
    elseif isequal(size(manual_sigma),[n 8]), sigma_all=manual_sigma; sigma_source(:)="user supplied 1-sigma";
    else, error('manual_sigma must be [], a scalar, one sigma/group, or an nGroups-by-8 matrix.'); end
    sigma_source(:,metric_index)="user supplied 1-sigma";
end
N=all_camera_results(:,1);
no_atoms=~isfinite(N)|N<=0; % selected atom image: exclude the whole shot from all 8 metrics
manual_excluded=ismember(run_id,manual_exclude(:));
excluded=no_atoms|manual_excluded;
weighted=false(1,8);
for k=1:8
    weighted(k)=any(isfinite(all_camera_results(:,k)) & ~excluded & ...
        isfinite(sigma_all(:,k)) & sigma_all(:,k)>0);
end
S=struct('raw_sigma',sigma_all,'sigma_source',sigma_source, ...
    'weights',zeros(n,8),'used',false(n,8),'mean',nan(np,8), ...
    'sem',nan(np,8),'std',nan(np,8),'n_total',repmat(repeats,np,8), ...
    'n_used',zeros(np,8),'method',strings(np,8),'names',{names});
for p=1:np
    rows=find(param_index==p);
    for k=1:8
        v=all_camera_results(rows,k); s=sigma_all(rows,k);
        keep=isfinite(v)&~excluded(rows);
        if weighted(k)
            keep=keep&isfinite(s)&s>0;
            S.method(p,k)="inverse_variance";
        else
            S.method(p,k)="repeat_SEM";
        end
        count=nnz(keep); S.n_used(p,k)=count;
        if count==0, continue; end
        if weighted(k)
            scaled=(min(s(keep))./s(keep)).^2;
            w=scaled/sum(scaled); se=min(s(keep))/sqrt(sum(scaled));
        else
            w=ones(count,1)/count; se=NaN;
            if count>1, se=std(v(keep),0)/sqrt(count); end
        end
        S.mean(p,k)=sum(w.*v(keep)); S.sem(p,k)=se;
        if count>1, S.std(p,k)=std(v(keep),0); end
        S.weights(rows(keep),k)=w; S.used(rows(keep),k)=true;
    end
end
N=all_camera_results(:,1); value=all_camera_results(:,metric_index);
for i=1:n
    notes=strings(0,1);
    if strlength(reason(i))>0, notes(end+1)=reason(i); end
    if read_ok(i)&&~isfinite(N(i)), notes(end+1)="EXCLUDED all metrics: camera N is NaN/Inf"; end
    if read_ok(i)&&isfinite(N(i))&&N(i)<=0, notes(end+1)="EXCLUDED all metrics: camera N <= 0"; end
    if read_ok(i)&&~isfinite(value(i))&&metric_index~=1, notes(end+1)="Selected metric is nonfinite"; end
    peers=N(param_index==param_index(i)&isfinite(N)&N>0);
    if near_zero_fraction>0 && isfinite(N(i)) && N(i)>0 && ~isempty(peers) && ...
            abs(N(i))<near_zero_fraction*median(peers)
        notes(end+1)="Low N relative to repeats at this parameter (retained)";
    end
    if ~excluded(i)&&weighted(metric_index)&&isfinite(value(i))&& ...
            ~(isfinite(sigma_all(i,metric_index))&&sigma_all(i,metric_index)>0)
        notes(end+1)="Missing positive shot sigma; cannot define inverse-variance weight";
    end
    if manual_excluded(i), notes(end+1)="Explicitly excluded by manual_exclude"; end
    reason(i)=strjoin(notes,'; ');
end
sigma=sigma_all(:,metric_index); weight=S.weights(:,metric_index); used=S.used(:,metric_index);
raw_data=table(run_id,param_index,repeat_id,x_value,value,sigma,weight,used,read_ok,reason,source_file,camera_output);
raw_data.no_atoms=no_atoms; raw_data.manual_excluded=manual_excluded; raw_data.excluded=excluded;
raw_data.sigma_source=sigma_source(:,metric_index);
for k=1:8, raw_data.(names{k})=all_camera_results(:,k); end
processed_data=table(reshape(axis_values,[],1),S.mean(:,metric_index),S.sem(:,metric_index), ...
    S.std(:,metric_index),S.n_total(:,metric_index),S.n_used(:,metric_index),S.method(:,metric_index), ...
    'VariableNames',{'x_value','mean','sem','std','n_total','n_used','method'});
problem_files=raw_data(strlength(reason)>0, ...
    {'run_id','x_value','repeat_id','atom_number','value','sigma','weight','used','no_atoms','manual_excluded','excluded','reason'});
all_statistics=S;
end

function [sigma,source]=ca_camera_sigma(folder,index,v)
% Reuse archived camera errors. No quality flag removes a saved finite value.
sigma=nan(1,8); source=repmat("unavailable",1,8); d=struct;
file=fullfile(folder,sprintf('Fit_diagnostics_%d.mat',index));
if isfile(file)
    try
        data=load(file,'fitDiagnostics'); d=data.fitDiagnostics;
        if isfield(d,'relativeFitIntegralSE')&&isscalar(d.relativeFitIntegralSE)&& ...
                isfinite(d.relativeFitIntegralSE)&&d.relativeFitIntegralSE>0
            sigma(1)=abs(v(1))*d.relativeFitIntegralSE;
            source(1)="abs(camera N)*relativeFitIntegralSE (formal Gaussian covariance)";
        end
    catch
    end
end
file=fullfile(folder,sprintf('OD_quality_%d.mat',index));
if isfile(file)
    try
        inventory=whos('-file',file); fields=intersect({'quality','OD_processed'},{inventory.name});
        data=load(file,fields{:}); q=data.quality; roi=q.roi;
        if isfield(data,'OD_processed'), finite=isfinite(data.OD_processed);
        else, finite=logical(q.validMask); end
        assert(numel(roi)==4&&all(isfinite(roi))&&all(roi>=1)&&all(roi==fix(roi)));
        assert(roi(1)<=roi(2)&&roi(3)<=roi(4)&&roi(2)<=size(finite,2)&&roi(4)<=size(finite,1));
        inside=false(size(finite)); inside(roi(3):roi(4),roi(1):roi(2))=true;
        ns=nnz(finite&inside); nb=0;
        if isfield(q,'goodIlluminationMask')&&isequal(size(q.goodIlluminationMask),size(finite))
            nb=nnz(finite&~inside&logical(q.goodIlluminationMask));
        end
        noise=v(6);
        if ~(isfinite(noise)&&noise>0)&&isfield(q,'noiseOD'), noise=q.noiseOD; end
        if isscalar(noise)&&isfinite(noise)&&noise>0&&ns>0
            sigma(5)=noise*sqrt(ns); source(5)="camera noise * sqrt(nROI), independent-pixel approximation";
            if nb>0
                sigma(2)=noise*sqrt(ns+ns^2/nb);
                source(2)="camera noise * sqrt(nROI+nROI^2/nBG), independent-pixel approximation";
            end
        end
    catch
    end
end
if isfield(d,'status')&&strcmp(string(d.status),"fit_disabled")
    sigma(1)=NaN;
    if isfinite(v(1))&&isfinite(v(5))&&v(5)~=0&&isfinite(sigma(5))
        sigma(1)=abs(v(1)/v(5))*sigma(5); source(1)="unfitted camera N/OD conversion * OD sigma";
    end
end
sigma(~isfinite(sigma)|sigma<=0)=NaN; % unavailable error, not removal of the saved measurement
end

function [phase_summary,repeat_summary,period_summary,gap_summary,excluded_runs]=ca_report(raw_data,period)
% Detect patterns in selected acquisition positions, not in scan-repeat IDs.
assert(isscalar(period)&&isfinite(period)&&period>=1&&period==fix(period),'diagnostic_period must be a positive integer');
N=raw_data.atom_number; bad=~isfinite(N)|N<=0; nonfinite=~isfinite(N);
flagged=strlength(raw_data.reason)>0; n=height(raw_data);
phase=mod((0:n-1)',period)+1;
phase_summary=table((1:period)',zeros(period,1),zeros(period,1),zeros(period,1),zeros(period,1),zeros(period,1), ...
    'VariableNames',{'acquisition_phase','n_total','n_nonfinite_N','n_no_atoms','no_atom_fraction','n_flagged'});
for k=1:period
    members=phase==k; count=nnz(members);
    fraction=NaN; if count>0, fraction=nnz(members&bad)/count; end
    phase_summary{k,2:6}=[count,nnz(members&nonfinite),nnz(members&bad),fraction,nnz(members&flagged)];
end
ids=unique(raw_data.repeat_id);
repeat_summary=table(ids,zeros(numel(ids),1),zeros(numel(ids),1),zeros(numel(ids),1), ...
    'VariableNames',{'repeat_id','n_total','n_nonfinite_N','n_no_atoms'});
for k=1:numel(ids)
    members=raw_data.repeat_id==ids(k);
    repeat_summary{k,2:4}=[nnz(members),nnz(members&nonfinite),nnz(members&bad)];
end
% A strict periodic mask requires >=3 observations of every phase and both
% good/bad shots. All-empty and all-good sequences are not called periodic.
periods=(2:max(2,min(10,floor(n/3))))';
period_summary=table(periods,zeros(numel(periods),1),zeros(numel(periods),1), ...
    zeros(numel(periods),1),false(numel(periods),1), ...
    'VariableNames',{'period_in_selected_shots','min_phase_fraction','max_phase_fraction', ...
    'n_always_bad_phases_with_3_or_more','exact_periodic_mask'});
for k=1:numel(periods)
    p=periods(k); fractions=nan(p,1); counts=zeros(p,1); numbers=counts;
    for j=1:p
        members=mod((0:n-1)',p)+1==j; counts(j)=nnz(members); numbers(j)=nnz(members&bad);
        if counts(j)>0, fractions(j)=numbers(j)/counts(j); end
    end
    finite=fractions(isfinite(fractions));
    period_summary.min_phase_fraction(k)=min(finite); period_summary.max_phase_fraction(k)=max(finite);
    period_summary.n_always_bad_phases_with_3_or_more(k)=nnz(counts>=3&numbers==counts);
    period_summary.exact_periodic_mask(k)=all(counts>=3)&&any(bad)&&~all(bad)&& ...
        all(numbers==0|numbers==counts);
end
positions=find(bad); group_gaps=diff(raw_data.run_id(positions));
if isempty(group_gaps)
    gap_summary=table(zeros(0,1),zeros(0,1),'VariableNames',{'group_number_gap','count'});
else
    [gaps,~,index]=unique(group_gaps);
    gap_summary=table(gaps,accumarray(index,1),'VariableNames',{'group_number_gap','count'});
end
start=find(bad&[true;~bad(1:end-1)]); finish=find(bad&[~bad(2:end);true]);
excluded_runs=table(start,finish,raw_data.run_id(start),raw_data.run_id(finish),finish-start+1, ...
    'VariableNames',{'first_selected_position','last_selected_position','first_group','last_group','n_selected_shots'});
fprintf('\nExcluded no-atom/unusable-N group numbers (N NaN/Inf or <=0):\n'); disp(raw_data.run_id(bad)');
fprintf('Manual exclusions (kept separate from pattern detection):\n'); disp(raw_data.run_id(raw_data.manual_excluded)');
fprintf('Acquisition phase modulo %d, relative to the FIRST SELECTED group:\n',period); disp(phase_summary);
fprintf('Actual scan-repeat summary:\n'); disp(repeat_summary);
fprintf('Gaps between no-atom group numbers:\n'); disp(gap_summary);
fprintf('Consecutive excluded selected shots (with run_step>1 the file numbers need not be adjacent):\n');
disp(excluded_runs(excluded_runs.n_selected_shots>=2,:));
exact=period_summary.period_in_selected_shots(period_summary.exact_periodic_mask);
if isempty(exact)
    fprintf('No exact repeated exclusion pattern found for selected-shot periods 2..%d; phase biases are not proof of a fixed cycle.\n',periods(end));
else
    fprintf('Exact repeated exclusion masks found in THIS selected sequence (minimum 3 observations/phase):\n'); disp(exact');
end
end
