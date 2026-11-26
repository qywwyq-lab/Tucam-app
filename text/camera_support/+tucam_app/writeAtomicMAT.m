function writeAtomicMAT(filename, payload)
% Publish plain-data MAT files only after a same-directory write completes.
assert(isstruct(payload) && isscalar(payload),'TUcamera:QueuePayload','Expected scalar struct.');
folder=fileparts(filename); if ~isfolder(folder), mkdir(folder); end
temporary=[tempname(folder),'.mat'];
cleanup=onCleanup(@()removeTemporary(temporary)); %#ok<NASGU>
save(temporary,'-struct','payload','-v7');
[ok,message]=movefile(temporary,filename,'f');
assert(ok,'TUcamera:QueuePublish','Cannot publish %s: %s',filename,message);
end
function removeTemporary(path)
if isfile(path), delete(path); end
end
