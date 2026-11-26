function detail=reportProcessingError(exception,rawFolder,processFolder)
% Preserve the exact stack and function resolution for a processing failure.
rootFolder=fileparts(fileparts(mfilename('fullpath')));
logPath=fullfile(rootFolder,'processing_debug.log');
detail=sprintf('%s [%s]',exception.message,exception.identifier);
if ~isempty(exception.stack)
    detail=sprintf('%s\n%s:%d',detail,exception.stack(1).name,exception.stack(1).line);
end
try
    f=fopen(logPath,'a','n','UTF-8');
    if f<0, return; end
    finish=onCleanup(@()fclose(f));
    fprintf(f,'\n[%s] cwd=%s\nraw=%s\nprocess=%s\n', ...
        datestr(now,'yyyy-mm-dd HH:MM:SS'),pwd,rawFolder,processFolder);
    fprintf(f,'OD=%s\nFR=%s\nCore=%s\n',which('tucam_app.opticalDensity'), ...
        which('tucam_app.fringeReduction'),which('tucam_app.absorptionCore'));
    fprintf(f,'%s\n',getReport(exception,'extended','hyperlinks','off'));
    detail=sprintf('%s\n详细日志：%s',detail,logPath);
catch
    % The original error remains visible even if the log cannot be written.
end
end
