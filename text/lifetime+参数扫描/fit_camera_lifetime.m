%% 相机原子数寿命：修改本节参数，然后运行脚本
% 独立脚本，直接读相机已保存的原子数，不重算 OD、不打开 GUI。
% 以下日期/组号/时间仅为填写示例，必须改成实际寿命测量时序。
% 不执行 clear/clc/close all；原始表、平均表和拟合结果保留在工作区。
data_root = 'E:\data';
date = '2026-11-25';
first_group = 110;
last_group = 123;
run_step = 1;
atom_index = 1;                  % 每组中第几张原子图
times_ms = 50:50:700;           % 每个参数点的lifetime，单位 ms
repeats = 1;
repeat_order = 'point';          % point: 同一时间连拍；cycle: 完整时间扫描重复
manual_exclude = [];            % 手动排除的组号；原值仍保留在 raw_data
near_zero_fraction = 0.1;        % 小于同一时间点正值中位数的此比例时仅提示，不自动剔除
manual_sigma = [];              % 仅保存单组误差供诊断；不参与寿命平均、SEM或拟合
diagnostic_period = 3;          % 仅核对每几组的采集相位，和实际repeat_id分开
fit_model = 'exponential';       % exponential: N0*exp(-t/tau)
                                % exponential_offset: N0*exp(-t/tau)+B
use_plot_style = true;          % 同目录有 Plot.m 时可统一图形样式
make_plots = true;
save_results = true;            % 自动保存CSV/MAT/PNG/FIG；不保存时改false
output_folder = 'E:\data\分析结果'; % 保存根目录；自动按日期/起止组号分文件夹

%% 可选批量调用接口；日常只改上面参数，lifetime_config可以不存在
if exist('lifetime_config','var') && isstruct(lifetime_config)
    fprintf('Using workspace lifetime_config overrides; clear lifetime_config to use only the parameters above.\n');
    ca_keys={'data_root','date','first','last','run_step','atom_index','times_ms','repeats', ...
        'repeat_order','manual_exclude','near_zero_fraction','manual_sigma','diagnostic_period', ...
        'fit_model','use_plot_style','make_plots','save_results','output_folder'};
    ca_values={data_root,date,first_group,last_group,run_step,atom_index,times_ms,repeats, ...
        repeat_order,manual_exclude,near_zero_fraction,manual_sigma,diagnostic_period, ...
        fit_model,use_plot_style,make_plots,save_results,output_folder};
    for ca_k=1:numel(ca_keys)
        if isfield(lifetime_config,ca_keys{ca_k}), ca_values{ca_k}=lifetime_config.(ca_keys{ca_k}); end
    end
    [data_root,date,first_group,last_group,run_step,atom_index,times_ms,repeats, ...
        repeat_order,manual_exclude,near_zero_fraction,manual_sigma,diagnostic_period, ...
        fit_model,use_plot_style,make_plots,save_results,output_folder]=ca_values{:};
end

%% 读取并平均；N非有限或<=0整组不参与统计，原值仍保留在raw_data
[raw_data, processed_data, problem_files, all_camera_results,all_statistics] = ca_read_average( ...
    data_root, date, first_group, last_group, run_step, atom_index, ...
    times_ms, repeats, repeat_order, manual_exclude, near_zero_fraction, manual_sigma, 1);
problem_groups=problem_files.run_id;
no_atom_groups=raw_data.run_id(raw_data.no_atoms);
excluded_groups=raw_data.run_id(raw_data.excluded);
excluded_files=raw_data(raw_data.excluded,{'run_id','atom_number','no_atoms','manual_excluded','reason'});
nonfinite_groups=raw_data.run_id(~isfinite(raw_data.atom_number));
missing_groups=no_atom_groups;
problem_intervals=diff(missing_groups);
[phase_summary,repeat_summary,period_summary,gap_summary,excluded_runs]=ca_report(raw_data,diagnostic_period);
%% 直接在原子数空间拟合；修改 processed_data 后可单独运行本节
% 不取 log(N)；SEM全部有限且>0时加权，否则所有有效均值点一起等权拟合。
fit_result = ca_lifetime_fit(processed_data.x_value, processed_data.mean, ...
    processed_data.sem, fit_model);
fit_x = fit_result.x_data(fit_result.keep);
fit_y = fit_result.y_data(fit_result.keep);
fit_error = fit_result.error_data(fit_result.keep);
fit_weights = fit_result.weights(fit_result.keep); % 归一化权重；无SEM时为等权
tau_ms = fit_result.tau_ms;
tau_error_ms = fit_result.tau_error_ms;
fit_curve = table(fit_result.x_curve, fit_result.y_curve, fit_result.y_curve_error, ...
    'VariableNames', {'time_ms','N_fit','N_fit_error'});
lifetime_summary = table(string(fit_model), fit_result.N0, fit_result.N0_error, ...
    tau_ms, tau_error_ms, tau_ms/1000, tau_error_ms/1000, ...
    fit_result.B, fit_result.B_error, fit_result.chi2_reduced, nnz(fit_result.keep), ...
    string(fit_result.status), string(fit_result.weighting), ...
    'VariableNames', {'model','N0','N0_error','tau_ms', ...
    'tau_error_ms','tau_s','tau_error_s','B','B_error','chi2_reduced','n_fit','status','weighting'});
disp(lifetime_summary);
fprintf('%s\n', fit_result.message);
if ~isempty(problem_files), disp(problem_files); end

%% 作图：浅灰为各组相机值，蓝点为均值，误差棒仅为重复SEM，红线为拟合
lifetime_figure=[];
if make_plots
lifetime_figure = figure('Color','w','Name','相机原子数寿命');
ax = axes(lifetime_figure); hold(ax,'on');
raw_ok = isfinite(raw_data.x_value) & isfinite(raw_data.value) & ~raw_data.excluded;
scatter(ax,raw_data.x_value(raw_ok),raw_data.value(raw_ok),20,[0.7 0.7 0.7], ...
    'filled','DisplayName','Camera results');
excluded_plot=isfinite(raw_data.x_value)&isfinite(raw_data.value)&raw_data.excluded;
if any(excluded_plot)
    scatter(ax,raw_data.x_value(excluded_plot),raw_data.value(excluded_plot),30,[.8 .2 .2], ...
        'x','DisplayName','Excluded groups');
end
mean_ok = isfinite(processed_data.x_value) & isfinite(processed_data.mean);
error_ok=mean_ok & processed_data.n_used>=2 & isfinite(processed_data.sem) & processed_data.sem>0;
mean_label='Mean'; if any(error_ok), mean_label='Mean and SEM'; end
plot(ax,processed_data.x_value(mean_ok),processed_data.mean(mean_ok),'o', ...
    'LineStyle','none','Color',[0 0.35 0.7], ...
    'MarkerFaceColor',[0 0.35 0.7],'DisplayName',mean_label);
if any(error_ok)
    errorbar(ax,processed_data.x_value(error_ok),processed_data.mean(error_ok), ...
        processed_data.sem(error_ok),'LineStyle','none','Color',[0 0.35 0.7], ...
        'HandleVisibility','off');
end
if ~isempty(fit_curve)
    plot(ax,fit_curve.time_ms,fit_curve.N_fit,'-','Color',[0.8 0.15 0.1], ...
        'LineWidth',1.5,'DisplayName','Lifetime fit');
end
xlabel(ax,'Time (ms)'); ylabel(ax,'Atom number'); grid(ax,'on'); box(ax,'on');
title(ax,sprintf('%s | groups %d-%d | %s',date,first_group,last_group,fit_model), ...
    'Interpreter','none');
if strcmp(fit_result.status,'ok')
    if isfinite(tau_error_ms)
        fit_label = sprintf('\\tau = %.6g \\pm %.3g ms',tau_ms,tau_error_ms);
    else
        fit_label = sprintf('\\tau = %.6g ms (uncertainty unavailable)',tau_ms);
    end
else
    fit_label = ['Fit: ' fit_result.status];
end
text(ax,0.98,0.95,fit_label,'Units','normalized','HorizontalAlignment','right', ...
    'VerticalAlignment','top','Interpreter','tex');
legend(ax,'show','Location','southwest');
if use_plot_style && exist('Plot','file')==2
    plot_style = Plot(lifetime_figure,true); %#ok<NASGU>
    plot_style.FontName='Times New Roman'; plot_style.FontSize=16;
end
% 无误差条时也为边界上的散点留出显示空间。
plot_limits=ylim(ax); plot_margin=0.05*diff(plot_limits);
ylim(ax,plot_limits+[-plot_margin plot_margin]);
end
if save_results
    result_folder=fullfile(output_folder,char(date),sprintf('%d-%d',first_group,last_group));
    if ~isfolder(result_folder), mkdir(result_folder); end
    result_index=1;
    result_name=fullfile(result_folder,sprintf('lifetime_%03d',result_index));
    while ~isempty(dir([result_name '.*'])) || ~isempty(dir([result_name '_*']))
        result_index=result_index+1;
        result_name=fullfile(result_folder,sprintf('lifetime_%03d',result_index));
    end
    save([result_name '.mat'],'raw_data','processed_data','problem_files','all_camera_results','all_statistics', ...
        'fit_result','fit_curve','lifetime_summary','fit_x','fit_y','fit_error','fit_weights', ...
        'tau_ms','tau_error_ms','times_ms','repeats','repeat_order','manual_exclude', ...
        'excluded_files','no_atom_groups','excluded_groups','phase_summary','repeat_summary', ...
        'period_summary','gap_summary','excluded_runs', ...
        'date','first_group','last_group','run_step','atom_index','result_folder','result_index');
    writetable(removevars(raw_data,'camera_output'),[result_name '_raw.csv']);
    writetable(processed_data,[result_name '_mean.csv']);
    writetable(excluded_files,[result_name '_excluded.csv']); writetable(period_summary,[result_name '_periods.csv']);
    writetable(lifetime_summary,[result_name '_lifetime.csv']);
    writetable(fit_curve,[result_name '_curve.csv']);
    if isgraphics(lifetime_figure)
        exportgraphics(lifetime_figure,[result_name '.png'],'Resolution',300);
        savefig(lifetime_figure,[result_name '.fig']);
    end
    fprintf('Results saved: %s\n',result_name);
end
% 手动调整：命令行输入 curveFitter 打开 App，再导入工作区中的
% fit_x、fit_y、fit_weights；自定义方程 N0*exp(-x/tau) 或 N0*exp(-x/tau)+B。
% App 的 X 单位同样是 ms。脚本默认直接拟合，不自动打开 App。

function fit = ca_lifetime_fit(x,y,se,model)
% SEM齐全时WLS；缺失/零SEM时所有有效点OLS，参数误差由残差估计。
% tau>0，N0/B允许带符号；不伪造数据点SEM。
x=double(x(:)); y=double(y(:)); se=double(se(:));
model=char(string(model)); hasB=strcmp(model,'exponential_offset');
assert(any(strcmp(model,{'exponential','exponential_offset'})), ...
    'fit_model 应为 exponential 或 exponential_offset。');
assert(numel(x)==numel(y) && numel(x)==numel(se),'时间、均值、误差长度不一致。');
p=2+hasB; names={'N0','tau_ms'}; if hasB, names{3}='B'; end
keep=isfinite(x)&isfinite(y);
weighted_fit=any(keep) && all(isfinite(se(keep)) & se(keep)>0);
if weighted_fit
    weighting='inverse_variance';
    fit_note='SEM加权WLS，参数协方差使用给定SEM，不乘残差均方。';
else
    weighting='unweighted';
    fit_note='SEM缺失或非正，所有有效均值点等权OLS；参数协方差乘RSS/(n-p)。';
end
fit=struct('model',model,'parameter_names',{names},'parameters',nan(p,1), ...
    'parameter_error',nan(p,1),'covariance',nan(p),'x_data',x,'y_data',y, ...
    'error_data',se,'keep',keep,'weights',zeros(size(x)),'tau_ms',NaN, ...
    'tau_error_ms',NaN,'N0',NaN,'N0_error',NaN,'B',0,'B_error',0, ...
    'chi2',NaN,'dof',nnz(keep)-p,'chi2_reduced',NaN,'x_curve',zeros(0,1), ...
    'y_curve',zeros(0,1),'y_curve_error',zeros(0,1),'status','insufficient_data', ...
    'message','有效时间点不足，数据仍保留在工作区。', ...
    'weighting',weighting,'residual_sse',NaN,'residual_std',NaN,'note',fit_note);
if hasB, fit.B=NaN; fit.B_error=NaN; end
if any(keep)
    if weighted_fit
        error_scale=min(se(keep)); w=error_scale./se(keep);
    else
        error_scale=1; w=ones(nnz(keep),1);
    end
    fit.weights(keep)=w.^2/sum(w.^2);
end
if nnz(keep)<p, return; end
xx=x(keep); yy=y(keep); t_ref=min(xx); span=max(xx)-t_ref;
if numel(unique(xx))<p || ~isfinite(span) || span<=0
    fit.status='rank_deficient'; fit.message='不同时间点不足，寿命不可识别。'; return;
end
d=(xx-t_ref)/span; y_scale=max(abs(yy)); if y_scale==0, y_scale=1; end
yn=yy/y_scale; lo=max(-700,log(min(d(d>0)))-12); hi=log(1/eps);
q_grid=linspace(lo,hi,max(97,ceil((hi-lo)/0.5)+1)); score=nan(size(q_grid));
for k=1:numel(q_grid), score(k)=ca_profile(q_grid(k),d,yn,w,hasB); end
valid=find(isfinite(score)&score<1e100);
if isempty(valid), fit.status='rank_deficient'; fit.message='寿命线性子问题无可识别解。'; return; end
[best_score,j]=min(score(valid)); q=q_grid(valid(j)); flag=0;
local=find(score(2:end-1)<=score(1:end-2)&score(2:end-1)<=score(3:end))+1;
[~,ord]=sort(score(valid)); top=valid(ord(1:min(5,numel(ord))));
candidates=unique([local(:);top(:)]);
opts=optimset('Display','off','TolX',1e-11,'MaxIter',500,'MaxFunEvals',1000);
for k=reshape(candidates,1,[])
    if k==1 || k==numel(q_grid), continue; end
    [candidate,value,exitflag]=fminbnd(@(v)ca_profile(v,d,yn,w,hasB), ...
        q_grid(k-1),q_grid(k+1),opts);
    if value<best_score || (abs(value-best_score)<=eps(max(1,best_score)) && ...
            abs(candidate-q)<1e-4 && flag<=0 && exitflag>0)
        q=candidate; best_score=value; flag=exitflag;
    end
end
[~,linear]=ca_profile(q,d,yn,w,hasB);
tau=span*exp(q); Aref=y_scale*linear(1); B=0; if hasB, B=y_scale*linear(2); end
[prediction,J]=ca_exp(xx,t_ref,Aref,tau,B,hasB);
fit.x_curve=linspace(min(xx),max(xx),301)';
[fit.y_curve,curveJ]=ca_exp(fit.x_curve,t_ref,Aref,tau,B,hasB);
fit.y_curve_error=nan(size(fit.x_curve));
[~,factor,identified]=ca_linear(J,zeros(size(xx)),w,error_scale);
ratio=exp(t_ref/tau); N0=Aref*ratio;
fit.parameters=[N0;tau]; if hasB, fit.parameters(3)=B; end
fit.N0=N0; fit.B=B; fit.tau_ms=tau;
fit.residual_sse=sum((yy-prediction).^2);
if fit.dof>0, fit.residual_std=sqrt(fit.residual_sse/fit.dof); end
if weighted_fit
    fit.chi2=sum(((yy-prediction)./se(keep)).^2);
    if fit.dof>0, fit.chi2_reduced=fit.chi2/fit.dof; end
elseif fit.dof>0
    factor=factor*fit.residual_std;
else
    fit.note=[fit.note ' 残差自由度不足，无法估计参数/曲线误差。'];
end
physical_ok=isfinite(ratio)&&ratio>0&&isfinite(N0);
if identified && (weighted_fit || fit.dof>0)
    fit.tau_error_ms=tau*norm(factor(2,:));
    fit.y_curve_error=sqrt(sum((curveJ*factor).^2,2));
    transform=[ratio,-N0*t_ref/tau;0,tau]; if hasB, transform(3,3)=1; end
    physical_factor=transform*factor;
    if physical_ok && all(isfinite(physical_factor(:)))
        fit.covariance=physical_factor*physical_factor';
        fit.parameter_error=sqrt(sum(physical_factor.^2,2));
        fit.N0_error=fit.parameter_error(1);
        if hasB, fit.B_error=fit.parameter_error(3); end
    else, physical_ok=false;
    end
end
flat=max(score(valid))-min(score(valid))<=128*eps(max(1,max(abs(score(valid)))));
if ~identified
    fit.status='rank_deficient'; fit.message='参数Jacobian秩不足，寿命误差不可可靠估计。';
elseif flat || q<=lo+1e-5 || q>=hi-1e-5
    fit.status='unidentifiable'; fit.message='寿命profile平坦或趋向零/无穷，无法给出可靠有限寿命。';
elseif ~physical_ok
    fit.status='unrepresentable_parameter'; fit.message='拟合曲线可计算，但外推t=0的N0或协方差超出数值范围。';
elseif flag<=0
    fit.status='not_converged'; fit.message='寿命profile优化未满足收敛准则。';
else
    fit.status='ok';
    if isfinite(fit.tau_error_ms)
        fit.message=sprintf('tau = %.6g +/- %.3g ms (%s)',tau,fit.tau_error_ms,weighting);
    else
        fit.message=sprintf('tau = %.6g ms (%s; uncertainty unavailable)',tau,weighting);
    end
end
fit.note=[fit.note ' 时间单位ms；N0定义于t=0。直接拟合带符号的原子数，不取log(N)。' ...
    'tau正值以外不限制振幅/底数符号。寿命误差为局部线性近似。'];
end

function [score,beta]=ca_profile(q,d,y,w,hasB)
g=exp(-d/exp(q)); X=g; if hasB, X(:,2)=1; end
[beta,~,ok]=ca_linear(X,y,w,1); score=1e100;
if ok, score=sum(((X*beta-y).*w).^2); end
if ~isfinite(score), score=1e100; end
end

function [beta,factor,ok]=ca_linear(X,y,w,error_scale)
Xw=X.*w; yw=y.*w; norms=sqrt(sum(Xw.^2,1));
beta=nan(size(X,2),1); factor=nan(size(X,2)); ok=false;
if any(~isfinite(norms)|norms==0) || any(~isfinite(Xw(:))), return; end
A=Xw./norms; [Q,R]=qr(A,0); s=svd(R);
if isempty(s) || min(s)<=max(size(A))*eps(max(s)), return; end
beta=(R\(Q'*yw))./norms'; factor=(error_scale*(R\eye(size(R))))./norms';
ok=all(isfinite(beta))&&all(isfinite(factor(:)));
end

function [y,J]=ca_exp(x,t_ref,A,tau,B,hasB)
z=(x-t_ref)/tau; g=exp(-z); gz=g.*z; gz(g==0)=0;
y=A*g+B; J=[g,A*gz]; if hasB, J(:,3)=1; end
end

% 以下是本脚本自带的相机读取、统计与组号核对函数，日常无需修改。
function [raw_data,processed_data,problem_files,all_camera_results,all_statistics] = ...
    ca_read_average(data_root,date,first,last,run_step,atom_index,axis_values, ...
    repeats,repeat_order,manual_exclude,near_zero_fraction,manual_sigma,metric_index)
% Lifetime statistics: equal repeat means and sample SEM. Camera sigma is diagnostic only.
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
S=struct('raw_sigma',sigma_all,'sigma_source',sigma_source, ...
    'weights',zeros(n,8),'used',false(n,8),'mean',nan(np,8), ...
    'sem',nan(np,8),'std',nan(np,8),'n_total',repmat(repeats,np,8), ...
    'n_used',zeros(np,8),'method',strings(np,8),'names',{names});
for p=1:np
    rows=find(param_index==p);
    for k=1:8
        v=all_camera_results(rows,k);
        keep=isfinite(v)&~excluded(rows);
        S.method(p,k)="repeat_SEM";
        count=nnz(keep); S.n_used(p,k)=count;
        if count==0, continue; end
        w=ones(count,1)/count; se=NaN;
        if count>1, se=std(v(keep),0)/sqrt(count); end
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
