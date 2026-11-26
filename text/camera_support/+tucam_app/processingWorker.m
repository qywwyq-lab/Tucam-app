function processingWorker(rootFolder,token,parentPID,options)
% One independent MATLAB process; no camera, Arduino, or App objects here.
if nargin<4, options=struct; end
if ~isfield(options,'SinglePass'), options.SinglePass=false; end
if ~isfield(options,'Processor'), options.Processor=@tucam_app.processSavedSequence; end
if ~isfield(options,'Archiver'), options.Archiver=@tucam_app.archiveSavedResult; end
if ~isfield(options,'SkipArchive'), options.SkipArchive=false; end
rootFolder=char(rootFolder); token=char(token);
loaded=load(fullfile(rootFolder,'session.mat'),'session');
assert(strcmp(loaded.session.token,token),'TUcamera:WorkerToken','Queue token mismatch.');
try
    lock=System.IO.File.Open(fullfile(rootFolder,'worker.lock'),System.IO.FileMode.OpenOrCreate, ...
        System.IO.FileAccess.ReadWrite,System.IO.FileShare.None);
catch
    fprintf('Another worker already owns this queue.\n'); return
end
lockCleanup=onCleanup(@()lock.Dispose()); %#ok<NASGU>
set(groot,'defaultFigureVisible','off');
worker=struct('pid',feature('getpid'),'parentPID',parentPID,'sessionToken',token, ...
    'startedUTC',utcNow(),'state','ready');
tucam_app.writeAtomicMAT(fullfile(rootFolder,'worker_ready.mat'),struct('worker',worker));
lastHeartbeat=tic;
while true
    % Explicit filenames are sorted by fixed-width queue index, never mtime.
    running=dir(fullfile(rootFolder,'job_*.running.mat'));
    pending=dir(fullfile(rootFolder,'job_*.pending.mat'));
    candidates=[running;pending];
    if ~isempty(candidates)
        [~,order]=sort({candidates.name}); candidate=candidates(order(1));
        oldPath=fullfile(rootFolder,candidate.name);
        stem=regexprep(oldPath,'\.(pending|running)\.mat$','');
        runningPath=[stem,'.running.mat'];
        if endsWith(oldPath,'.pending.mat'), movefile(oldPath,runningPath); end
        queueIndex=indexFromStem(stem);
        try
            loaded=load(runningPath,'job'); job=loaded.job;
            validateJob(job,queueIndex);
        catch ME
            % A corrupt manifest must not poison every subsequent restart.
            % Preserve the original file and publish a terminal queue error.
            result=invalidFileResult(queueIndex,runningPath,ME);
            tucam_app.writeAtomicMAT([stem,'.error.mat'],struct('result',result));
            movefile(runningPath,[stem,'.malformed.mat'],'f');
            fprintf('JOB_FILE_ERROR queue=%d %s\n',queueIndex,ME.message);
            continue
        end
        if ~isfile([stem,'.result.mat']) && ~isfile([stem,'.error.mat'])
            try
                began=tic;
                result=options.Processor(job);
                result.success=true; result.id=job.id;
                result.queueIndex=job.queueIndex; result.groupNumber=job.groupNumber;
                result.workerPID=feature('getpid'); result.completedUTC=utcNow();
                result.timings.workerNumericTotal=toc(began);
                tucam_app.writeAtomicMAT([stem,'.result.mat'],struct('result',result));
                fprintf('NUMERIC_READY queue=%d group=%d time=%.3fs\n',job.queueIndex,job.groupNumber,toc(began));
            catch ME
                result=struct('success',false,'id',job.id,'queueIndex',job.queueIndex, ...
                    'groupNumber',job.groupNumber,'message',ME.message,'identifier',ME.identifier, ...
                    'stack',ME.stack,'completedUTC',utcNow());
                tucam_app.writeAtomicMAT([stem,'.error.mat'],struct('result',result));
                fprintf('PROCESSING_ERROR queue=%d group=%d %s\n',job.queueIndex,job.groupNumber,ME.message);
            end
        end
        if isfile([stem,'.error.mat'])
            movefile(runningPath,[stem,'.failed.mat'],'f');
        else
            % Durable archive task survives a crash after numerical publication.
            tucam_app.writeAtomicMAT([stem,'.archive.mat'],struct('job',job));
            movefile(runningPath,[stem,'.processed.mat'],'f');
        end
        clear result loaded job
    else
        archives=dir(fullfile(rootFolder,'job_*.archive.mat'));
        if ~isempty(archives)
            [~,order]=sort({archives.name}); candidate=archives(order(1));
            archivePath=fullfile(rootFolder,candidate.name);
            stem=regexprep(archivePath,'\.archive\.mat$','');
            queueIndex=indexFromStem(stem);
            job=[];
            try
                jobData=load(archivePath,'job'); job=jobData.job;
                validateJob(job,queueIndex);
                if isfile([stem,'.done.mat'])
                    % Crash after done publication but before archive removal.
                    delete(archivePath);
                    continue
                end
                if ~options.SkipArchive && job.saveFigures
                    resultData=load([stem,'.result.mat'],'result');
                    timings=options.Archiver(job,resultData.result); %#ok<NASGU>
                else
                    timings=struct('skipped',true); %#ok<NASGU>
                end
                completed=struct('queueIndex',job.queueIndex,'groupNumber',job.groupNumber, ...
                    'completedUTC',utcNow(),'timings',timings);
                tucam_app.writeAtomicMAT([stem,'.done.mat'],struct('completed',completed));
                delete(archivePath);
            catch ME
                groupNumber=NaN;
                if exist('job','var') && isstruct(job) && isscalar(job) && ...
                        isfield(job,'groupNumber') && isnumeric(job.groupNumber) && isscalar(job.groupNumber)
                    groupNumber=job.groupNumber;
                end
                archiveError=struct('message',ME.message,'identifier',ME.identifier,'stack',ME.stack, ...
                    'queueIndex',queueIndex,'groupNumber',groupNumber,'sourceFile',archivePath,'completedUTC',utcNow());
                tucam_app.writeAtomicMAT([stem,'.archive_error.mat'],struct('archiveError',archiveError));
                % Mark visibly failed, preserve the full task for manual retry.
                movefile(archivePath,[stem,'.archive_failed.mat'],'f');
                fprintf('ARCHIVE_ERROR queue=%d group=%g %s\n',queueIndex,groupNumber,ME.message);
            end
            clear jobData resultData job
        elseif options.SinglePass || isfile(fullfile(rootFolder,'finish.request')) || ~parentAlive(parentPID)
            break
        else
            pause(.10);
        end
    end
    if toc(lastHeartbeat)>=1
        worker.heartbeatUTC=utcNow();
        tucam_app.writeAtomicMAT(fullfile(rootFolder,'worker_ready.mat'),struct('worker',worker));
        lastHeartbeat=tic;
    end
end
worker.state='finished'; worker.finishedUTC=utcNow();
tucam_app.writeAtomicMAT(fullfile(rootFolder,'worker_finished.mat'),struct('worker',worker));
end
function validateJob(job,index)
assert(isstruct(job) && isscalar(job),'TUcamera:MalformedJob','Queue job must be a scalar struct.');
assert(isfield(job,'queueIndex') && isnumeric(job.queueIndex) && isscalar(job.queueIndex) && ...
    isfinite(job.queueIndex) && job.queueIndex==index,'TUcamera:MalformedJob','Job index differs from its queue filename.');
assert(isfield(job,'id') && (ischar(job.id) || (isstring(job.id) && isscalar(job.id))) && ...
    ~isempty(char(job.id)),'TUcamera:MalformedJob','Job has no valid ID.');
assert(isfield(job,'groupNumber') && isnumeric(job.groupNumber) && isscalar(job.groupNumber) && ...
    isfinite(job.groupNumber),'TUcamera:MalformedJob','Job has no valid group number.');
assert(isfield(job,'saveFigures') && (islogical(job.saveFigures) || isnumeric(job.saveFigures)) && ...
    isscalar(job.saveFigures) && any(job.saveFigures==[0 1]), ...
    'TUcamera:MalformedJob','Job has no valid saveFigures switch.');
end
function index=indexFromStem(stem)
[~,name]=fileparts(stem);
part=regexp(name,'^job_(\d+)$','tokens','once');
assert(~isempty(part),'TUcamera:MalformedJobName','Invalid queue filename: %s',stem);
index=str2double(part{1});
end
function result=invalidFileResult(index,path,exception)
result=struct('success',false,'id',sprintf('malformed-%08d',index), ...
    'queueIndex',index,'groupNumber',NaN,'message',exception.message, ...
    'identifier',exception.identifier,'stack',exception.stack,'sourceFile',path, ...
    'completedUTC',utcNow());
end
function alive=parentAlive(pid)
if isempty(pid) || pid<=0, alive=true; return; end
try
    parent=System.Diagnostics.Process.GetProcessById(int32(pid));
    alive=~parent.HasExited;
catch
    alive=false;
end
end
function value=utcNow()
value=char(datetime('now','TimeZone','UTC','Format','yyyy-MM-dd''T''HH:mm:ss.SSS''Z'''));
end
