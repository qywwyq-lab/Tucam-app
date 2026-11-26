classdef ProcessingQueue < handle
    % Disk-backed processing queue. The camera always belongs to the App.
    properties (SetAccess=private)
        RootFolder
        SupportFolder
        SessionToken
        NextQueueIndex=1
        NextResultIndex=1
        Process=[]
        LaunchEnabled=true
        LastWorkerError=''
        ParentPID
    end
    properties (Access=private)
        LastStart=[]
        LastStartUTC=[]
        LastReadyCheck=[]
        ReadyValidated=false
        NextArchiveNoticeIndex=1
        Closed=false
        FailedLaunches=0
    end
    methods
        function object=ProcessingQueue(supportFolder,rootFolder,launchWorker)
            if nargin<3, launchWorker=true; end
            object.SupportFolder=char(supportFolder);
            object.RootFolder=char(rootFolder);
            object.LaunchEnabled=logical(launchWorker);
            object.ParentPID=feature('getpid');
            if ~isfolder(object.RootFolder), mkdir(object.RootFolder); end
            sessionPath=fullfile(object.RootFolder,'session.mat');
            if isfile(sessionPath)
                old=load(sessionPath,'session');
                object.SessionToken=old.session.token;
                files=dir(fullfile(object.RootFolder,'job_*.mat'));
                values=[];
                for k=1:numel(files)
                    part=regexp(files(k).name,'^job_(\d+)\.','tokens','once');
                    if ~isempty(part), values(end+1)=str2double(part{1}); end %#ok<AGROW>
                end
                if ~isempty(values), object.NextQueueIndex=max(values)+1; end
                finishPath=fullfile(object.RootFolder,'finish.request');
                if isfile(finishPath), delete(finishPath); end
            else
                object.SessionToken=char(java.util.UUID.randomUUID());
                session=struct('token',object.SessionToken,'parentPID',object.ParentPID, ...
                    'supportFolder',object.SupportFolder,'createdUTC',utcNow(), ...
                    'pipelineVersion','2026-10-22-live-process-v1');
                tucam_app.writeAtomicMAT(sessionPath,struct('session',session));
            end
            object.ensureWorker(true);
        end

        function job=enqueue(object,job)
            assert(~object.Closed,'TUcamera:QueueClosed','Processing queue is closed.');
            job.queueIndex=object.NextQueueIndex;
            if ~isfield(job,'id') || isempty(job.id), job.id=char(java.util.UUID.randomUUID()); end
            job.queuedUTC=utcNow();
            stem=object.stem(job.queueIndex);
            assert(~isfile([stem,'.pending.mat']) && ~isfile([stem,'.running.mat']) && ...
                ~isfile([stem,'.result.mat']) && ~isfile([stem,'.error.mat']), ...
                'TUcamera:QueueCollision','Queue sequence is already occupied.');
            % A second, per-group manifest permits recovery of the frozen job.
            if isfield(job,'settingPath') && isfolder(job.settingPath)
                tucam_app.writeAtomicMAT(fullfile(job.settingPath,'processing_job.mat'),struct('job',job));
            end
            tucam_app.writeAtomicMAT([stem,'.pending.mat'],struct('job',job));
            object.NextQueueIndex=object.NextQueueIndex+1;
        end

        function [available,result]=nextResult(object)
            available=false; result=[];
            if object.NextResultIndex>=object.NextQueueIndex, return; end
            stem=object.stem(object.NextResultIndex);
            resultFile=[stem,'.result.mat']; errorFile=[stem,'.error.mat'];
            if ~isfile(resultFile) && ~isfile(errorFile), return; end
            candidates={resultFile,errorFile};
            for k=1:numel(candidates)
                source=candidates{k};
                if ~isfile(source), continue; end
                try
                    loaded=load(source,'result'); result=loaded.result;
                    assert(isstruct(result) && isscalar(result) && ...
                        isfield(result,'queueIndex') && isnumeric(result.queueIndex) && ...
                        isscalar(result.queueIndex) && result.queueIndex==object.NextResultIndex && ...
                        isfield(result,'success') && isscalar(result.success) && ...
                        (islogical(result.success) || isnumeric(result.success)) && ...
                        any(result.success==[0 1]), ...
                        'TUcamera:QueueIdentity','Result identity or schema mismatch.');
                    available=true;
                    break
                catch ME
                    % Preserve malformed output, but never block later groups.
                    quarantine=[source,'.corrupt_',char(java.util.UUID.randomUUID())];
                    [moved,message]=movefile(source,quarantine);
                    assert(moved,'TUcamera:QueueQuarantine','Cannot preserve malformed result: %s',message);
                    result=struct('success',false,'id',sprintf('malformed-result-%08d',object.NextResultIndex), ...
                        'queueIndex',object.NextResultIndex,'groupNumber',NaN, ...
                        'message',ME.message,'identifier',ME.identifier,'stack',ME.stack, ...
                        'sourceFile',quarantine);
                end
            end
            if ~available
                % Persist a terminal error so a reopened App also progresses.
                tucam_app.writeAtomicMAT(errorFile,struct('result',result));
            end
            available=true;
            object.NextResultIndex=object.NextResultIndex+1;
        end

        function count=pendingCount(object)
            count=object.NextQueueIndex-object.NextResultIndex;
        end

        function message=nextArchiveNotice(object)
            % Consume at most four tiny terminal markers per UI poll. No dir
            % scan and no rereading every historical archive status.
            message='';
            for k=1:4
                if object.NextArchiveNoticeIndex>=object.NextResultIndex, return; end
                index=object.NextArchiveNoticeIndex; stem=object.stem(index);
                if isfile([stem,'.error.mat']) || isfile([stem,'.done.mat'])
                    object.NextArchiveNoticeIndex=index+1;
                    continue
                end
                archiveErrorPath=[stem,'.archive_error.mat'];
                if ~isfile(archiveErrorPath), return; end
                try
                    loaded=load(archiveErrorPath,'archiveError'); detail=loaded.archiveError;
                    group=NaN;
                    if isfield(detail,'groupNumber') && isnumeric(detail.groupNumber) && isscalar(detail.groupNumber)
                        group=detail.groupNumber;
                    end
                    reason=char(string(detail.message));
                    if isfinite(group), label=sprintf('第%g组',group);
                    else, label=sprintf('队列任务%d',index); end
                    message=sprintf('[图片归档失败] %s：%s。原图和数值结果已保留；详情：%s',label,reason,archiveErrorPath);
                catch ME
                    message=sprintf('[图片归档状态异常] 队列任务%d：%s。原图和数值结果已保留；详情：%s', ...
                        index,ME.message,archiveErrorPath);
                end
                object.NextArchiveNoticeIndex=index+1;
                return
            end
        end

        function message=ensureWorker(object,force)
            if nargin<2, force=false; end
            message='';
            if ~object.LaunchEnabled || object.Closed, return; end
            try
                if ~isempty(object.Process) && ~object.Process.HasExited
                    % The Windows launcher may start before MATLAB is ready.
                    % Validate readiness once, throttled to one read/second.
                    if ~object.ReadyValidated && (isempty(object.LastReadyCheck) || toc(object.LastReadyCheck)>=1)
                        object.LastReadyCheck=tic;
                        if object.readyWorkerAlive()
                            object.ReadyValidated=true; object.FailedLaunches=0;
                            object.LastWorkerError='';
                        end
                    end
                    return
                end
            catch
                object.Process=[];
            end
            % Fallback for a launcher that detached despite -wait, or an App
            % reattaching to a queue that already has a live worker.
            [ready,actualProcess]=object.readyWorkerAlive();
            if ready
                object.Process=actualProcess;
                object.ReadyValidated=true; object.FailedLaunches=0;
                object.LastWorkerError=''; return
            end
            if ~force && object.pendingCount()==0
                % Numerical results may already be consumed while archives
                % remain. A worker crash must not strand those disk jobs.
                hasWork=~isempty(dir(fullfile(object.RootFolder,'job_*.pending.mat'))) || ...
                    ~isempty(dir(fullfile(object.RootFolder,'job_*.running.mat'))) || ...
                    ~isempty(dir(fullfile(object.RootFolder,'job_*.archive.mat')));
                if ~hasWork, return; end
            end
            if ~isempty(object.LastStart) && toc(object.LastStart)<10, return; end
            if object.FailedLaunches>=3 && ~force
                message='后台处理启动失败；原图与待处理任务已保留，请查看队列 worker.log。';
                return
            end
            try
                object.LastStart=tic;
                object.LastStartUTC=datetime('now','TimeZone','UTC');
                object.LastReadyCheck=[]; object.ReadyValidated=false;
                executable=fullfile(matlabroot,'bin','matlab.exe');
                assert(isfile(executable),'TUcamera:WorkerExecutable','MATLAB executable not found.');
                code=sprintf('addpath(''%s'');tucam_app.processingWorker(''%s'',''%s'',%d);', ...
                    escapeMATLAB(object.SupportFolder),escapeMATLAB(object.RootFolder), ...
                    escapeMATLAB(object.SessionToken),object.ParentPID);
                info=System.Diagnostics.ProcessStartInfo();
                info.FileName=executable;
                info.Arguments=sprintf('-wait -noFigureWindows -batch "%s" -logfile "%s"',code,fullfile(object.RootFolder,'worker.log'));
                info.WorkingDirectory=object.RootFolder;
                info.UseShellExecute=false; info.CreateNoWindow=true;
                info.WindowStyle=System.Diagnostics.ProcessWindowStyle.Hidden;
                process=System.Diagnostics.Process(); process.StartInfo=info;
                assert(process.Start(),'TUcamera:WorkerLaunch','MATLAB worker did not start.');
                object.Process=process;
                object.FailedLaunches=object.FailedLaunches+1;
                object.LastWorkerError='';
                message='后台处理进程正在准备；采集与原图保存可独立进行。';
            catch ME
                object.LastWorkerError=ME.message;
                object.FailedLaunches=object.FailedLaunches+1;
                message=['后台处理未启动，原图和任务保留：',ME.message];
            end
        end

        function finishWhenIdle(object)
            if object.Closed, return; end
            object.Closed=true;
            fid=fopen(fullfile(object.RootFolder,'finish.request'),'w');
            if fid>=0, fprintf(fid,'%s',utcNow()); fclose(fid); end
            % No wait, terminate, SDK call, or process reset on App close.
        end

        function filename=stem(object,index)
            filename=fullfile(object.RootFolder,sprintf('job_%08d',index));
        end
    end
    methods (Access=private)
        function [alive,process]=readyWorkerAlive(object)
            alive=false; process=[];
            path=fullfile(object.RootFolder,'worker_ready.mat');
            if ~isfile(path), return; end
            try
                loaded=load(path,'worker'); worker=loaded.worker;
                if ~isfield(worker,'sessionToken') || ~strcmp(char(worker.sessionToken),object.SessionToken) || ...
                        ~isfield(worker,'pid') || ~isscalar(worker.pid) || worker.pid==object.ParentPID || ...
                        ~isfield(worker,'startedUTC')
                    return
                end
                began=datetime(worker.startedUTC,'InputFormat','yyyy-MM-dd''T''HH:mm:ss.SSS''Z''','TimeZone','UTC');
                if ~isempty(object.LastStartUTC) && began<object.LastStartUTC-seconds(1), return; end
                process=System.Diagnostics.Process.GetProcessById(int32(worker.pid));
                if process.HasExited || ~strcmpi(char(process.ProcessName),'MATLAB'), return; end
                % Guard against a recycled OS PID matching a stale ready file.
                started=process.StartTime.ToUniversalTime();
                actual=datetime(double(started.Year),double(started.Month),double(started.Day), ...
                    double(started.Hour),double(started.Minute),double(started.Second), ...
                    'TimeZone','UTC')+milliseconds(double(started.Millisecond));
                if abs(seconds(actual-began))>120, return; end
                alive=true;
            catch
                % Incomplete/stale readiness is not a startup failure while
                % the launcher itself is alive; the next check can retry.
            end
        end
    end
end
function value=escapeMATLAB(value)
value=strrep(char(value),'''','''''');
end
function value=utcNow()
value=char(datetime('now','TimeZone','UTC','Format','yyyy-MM-dd''T''HH:mm:ss.SSS''Z'''));
end
