function [qc,message]=checkCaptureQuality(metadataPath)
% Show the actual failure, rather than hiding it behind a generic assertion.
qc=jsondecode(fileread(metadataPath));
message=sprintf('采集帧数 %d/%d，已保存 %d 张。', ...
    qc.captured_frames,qc.expected_frames,qc.saved_frames);
if ~qc.valid
    details=strjoin(string(qc.errors),newline);
    error('Camera:SequenceIntegrity','%s\n%s',message,details);
end
if isfield(qc,'identity_verification')
    switch qc.identity_verification
        case 'timestamp_order+count'
            message=[message,' 时间戳顺序检查通过。'];
        case 'counter_order+count'
            message=[message,' 可用帧号顺序检查通过。'];
        otherwise
            message=[message,' SDK未提供可用帧号/时间戳，仅完成返回状态、数量与文件检查。'];
    end
end
end
