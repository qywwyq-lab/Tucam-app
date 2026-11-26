function closeCameraSettings(ownerFigure)
% A settings window must not retain a disconnected/replaced controller.
panels=findall(groot,'Type','figure','Tag','TucamCameraSettingsPanel');
for k=1:numel(panels)
    if isequal(getappdata(panels(k),'CameraSettingsOwner'),ownerFigure)
        delete(panels(k));
    end
end
end
