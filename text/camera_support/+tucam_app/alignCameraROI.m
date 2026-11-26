function [x,y,w,h]=alignCameraROI(x,y,w,h)
% Aries 16 SDK grid. All adjusted values are returned and shown in the UI.
w=4*floor(min(800,max(4,round(w)))/4);
h=4*floor(min(600,max(4,round(h)))/4);
x=4*floor(min(800-w,max(0,round(x)))/4);
y=4*floor(min(600-h,max(0,round(y)))/4);
end
