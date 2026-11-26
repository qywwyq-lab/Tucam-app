 function [OD,noise_OD,SNRGain]=FringeReduction(raw_folder,ODnumber,numberofbg,atomphoto,roi_xmin,roi_ymin,roi_xmax,roi_ymax)
%% Input Area
tic;

% Background image (最后一张全黑背景图)
imagebg=double(imread([raw_folder,'\',num2str(atomphoto+numberofbg+1),'.tif']));

%% Read image
% ---- 核心修复 1：Atom 图像防负数/零保护（消除复数和 NaN） ----
temp_atom = double(imread([raw_folder,'\',num2str(ODnumber),'.tif'])) - imagebg;
temp_atom(temp_atom <= 0) = 1; 
imageatom = log(temp_atom);

[size_A,size_B]=size(imageatom);
imagelight=zeros(size_A,size_B,numberofbg);

% ---- 核心修复 2：Light_raw 图像防负数/零保护 ----
temp_light_raw = double(imread([raw_folder,'\',num2str(atomphoto+1),'.tif'])) - imagebg;
temp_light_raw(temp_light_raw <= 0) = 1;
imagelight_raw = log(temp_light_raw);

% ---- 核心修复 3：循环加载的所有 Light 图像防负数/零保护 ----
for i=1:numberofbg
    temp_l = double(imread([raw_folder,'\',num2str(i+atomphoto),'.tif'])) - imagebg;
    temp_l(temp_l <= 0) = 1;
    imagelight(:,:,i) = log(temp_l);
end

%% Generate Mask
x1=roi_xmin; x2=roi_xmax; y1=roi_ymin; y2=roi_ymax;
[M,N]=size(imagelight(:,:,1));
mask=ones(M,N);      

% ---- 核心修复 4：修正矩阵索引方向为 (Y行, X列) ----
mask(y1:y2, x1:x2)=0;

A=mask.*imageatom;
B=mask.*imagelight;

%% Calculating coefficient
% check if .mat file exists
try
    load([raw_folder,'Bmatrix.mat'],'Bmatrix');
catch
    Bmatrix=zeros(numberofbg,numberofbg);
    for i=1:1:numberofbg
        for j=1:1:i
            Bmatrix(i,j)=sum(sum(B(:,:,i).*B(:,:,j)));
            Bmatrix(j,i)=Bmatrix(i,j);
        end
    end
    %save([raw_folder,'Bmatrix.mat'],'Bmatrix')
end

for i=1:1:numberofbg
    b(i)=sum(sum(A.*B(:,:,i)));
end
c=Bmatrix\b';
for i=1:1:numberofbg
    q(:,:,i)=c(i)*imagelight(:,:,i);
end
lightbackground=sum(q,3);

%% OD Calculate       
OD=(lightbackground)-(imageatom);
OD(isnan(OD))=0;
OD(isinf(OD))=5.4;
countperpixel=mean(mean(lightbackground(y1:y2,x1:x2)));

OD_original=(imagelight_raw)-(imageatom);

% ---- 优化：原代码里写错了变量名，这里修正为对 OD_original 处理 NaN/Inf ----
OD_original(isnan(OD_original))=0;
OD_original(isinf(OD_original))=5.4;

%% Evaluation
noise_OD=sqrt(sum(sum((mask.*OD).^2))/(M*N-(y2-y1)*(x2-x1)));
noise_ODraw=sqrt(sum(sum((mask.*OD_original).^2))/(M*N-(y2-y1)*(x2-x1)));
SNRGain=noise_ODraw/noise_OD;

toc_t=toc;
%disp([datestr(now, 'yyyy-mm-dd HH:MM:SS '),'FringeReduction.m, ', num2str(toc_t),'s'])
end