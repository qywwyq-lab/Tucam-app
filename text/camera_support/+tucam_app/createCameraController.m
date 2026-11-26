function controller=createCameraController(previous)
% Absolute source paths avoid stale or current-folder controller copies.
if nargin<1 || isempty(previous), previous=py.None; end
folder=fileparts(fileparts(mfilename('fullpath')));
if int32(py.sys.path().count(folder))==0, insert(py.sys.path,int32(0),folder); end
loader=py.importlib.import_module('camera_runtime_loader_app');
controller=loader.create_controller(py.str(fullfile(folder,'tucam_controller_optimized.py')),previous);
end
