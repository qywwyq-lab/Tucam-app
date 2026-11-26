function result=sumFRData(baseFolder,dateText,numberText)
%SUMFRDATA Read archived FR matrices and form a signed, pixelwise sum.
% Read-only auxiliary preview. No interpolation, registration, smoothing,
% normalization, baseline subtraction or atom-number calculation is done.
% A pixel is valid only when it is finite in every included image.
[dateName,numbers]=parseSelection(dateText,numberText);
baseFolder=char(strtrim(string(baseFolder)));
assert(~isempty(baseFolder)&&isfolder(baseFolder),'tucam_app:FRSumFolder', ...
    '图像处理文件路径不存在：%s',baseFolder);
[~,leaf]=fileparts(baseFolder);
if strcmpi(leaf,'processdata')
    processRoot=baseFolder; dataRoot=fileparts(baseFolder);
else
    processRoot=fullfile(baseFolder,'processdata'); dataRoot=baseFolder;
end
dateFolder=fullfile(processRoot,dateName);
assert(isfolder(dateFolder),'tucam_app:FRSumDateFolder','没有该日期目录：%s',dateFolder);
sumImage=[]; valid=[]; included=[]; sources={}; skipped={}; notes={};
geometry=[]; geometrySource=''; unknownGeometry=[];
for number=numbers
    group=fullfile(dateFolder,num2str(number));
    [file,variable,isFigure]=findArchive(group);
    if isempty(file)
        skipped{end+1}=sprintf('%d：缺少FR数值文件',number); %#ok<AGROW>
        continue
    end
    [isFR,known]=frStatus(fullfile(group,'OD_quality_1.mat'));
    if known && ~isFR
        skipped{end+1}=sprintf('%d：存档标记未应用FR',number); %#ok<AGROW>
        continue
    end
    if ~known, notes{end+1}=sprintf('%d：旧存档无FR处理标记',number); end %#ok<AGROW>
    if isFigure
        value=readFigureData(file);
    else
        loaded=load(file,variable); value=loaded.(variable);
    end
    assert(isnumeric(value)&&isreal(value)&&ismatrix(value)&& ...
        ~isempty(value)&&numel(value)>1,'tucam_app:FRSumArray', ...
        '%d号FR数据不是实数二维矩阵。',number);
    value=double(value);
    if isempty(sumImage)
        sumImage=zeros(size(value)); valid=true(size(value));
    else
        assert(isequal(size(sumImage),size(value)),'tucam_app:FRSumSize', ...
            '%d号尺寸为%d×%d，与已选数据%d×%d不同，未累加。', ...
            number,size(value,1),size(value,2),size(sumImage,1),size(sumImage,2));
    end
    [position,positionSource]=captureGeometry(dataRoot,dateName,number,size(value));
    if isempty(position)
        unknownGeometry(end+1)=number; %#ok<AGROW>
    elseif isempty(geometry)
        geometry=position; geometrySource=positionSource;
    else
        assert(isequal(geometry,position),'tucam_app:FRSumPosition', ...
            '%d号的相机裁切位置与已选数据不同，不能按原像素直接累加。',number);
    end
    sumImage=sumImage+value;
    valid=valid & isfinite(value);
    included(end+1)=number; sources{end+1}=file; %#ok<AGROW>
end
assert(~isempty(included),'tucam_app:FRSumEmpty','没有可累加的FR数据。%s',strjoin(skipped,'；'));
valid=valid & isfinite(sumImage);
sumImage(~valid)=NaN;
assert(any(valid,'all'),'tucam_app:FRSumNoCommonPixels','所选FR数据没有共同有效像素，未生成预览。');
if ~isempty(unknownGeometry)
    notes{end+1}=['缺少实际裁切位置记录，按相同像素位置累加：',numberList(unknownGeometry)];
end
result=struct('data',sumImage,'validMask',valid,'date',dateName, ...
    'requestedNumbers',numbers,'includedNumbers',included,'count',numel(included), ...
    'sourceFiles',{sources},'skipped',{skipped},'notes',{notes}, ...
    'captureGeometry',geometry,'geometrySource',geometrySource, ...
    'operation','signed_pixelwise_sum','auxiliaryOnly',true);
end

function [dateName,numbers]=parseSelection(dateText,numberText)
text=char(strtrim(string(dateText)));
if ~isempty(regexp(text,'^\d{8}$','once')), format='yyyyMMdd';
elseif ~isempty(regexp(text,'^\d{4}-\d{2}-\d{2}$','once')), format='yyyy-MM-dd';
else, error('tucam_app:FRSumDate','日期请填2026-10-20或20261020。'); end
try
    date=datetime(text,'InputFormat',format,'Format',format);
    assert(strcmp(char(date),text));
catch
    error('tucam_app:FRSumDate','日期无效，请检查年月日。');
end
date.Format='yyyy-MM-dd'; dateName=char(date);
expression=char(strtrim(string(numberText)));
expression=regexprep(expression,'\s*[-~～:：–—]\s*','-');
expression=regexprep(expression,'[,，、;；\s]+',',');
tokens=strsplit(expression,','); numbers=[];
for k=1:numel(tokens)
    token=tokens{k};
    if isempty(token), continue; end
    % MATLAB drops the inner token of an optional noncapturing group in
    % this expression, so parse a range separately from a single number.
    part=regexp(token,'^(\d+)-(\d+)$','tokens','once');
    if ~isempty(part)
        first=str2double(part{1}); last=str2double(part{2});
    else
        assert(~isempty(regexp(token,'^\d+$','once')), ...
            'tucam_app:FRSumNumbers','编号请填5-10或5,7,9-12。');
        first=str2double(token); last=first;
    end
    assert(isfinite(first)&&isfinite(last)&&first>=0&&first<=flintmax&& ...
        last<=flintmax&&last>=first,'tucam_app:FRSumNumbers','编号范围无效：%s',token);
    assert(last-first+1<=5000 && numel(numbers)+last-first+1<=5000, ...
        'tucam_app:FRSumTooMany','一次最多选择5000个编号，请缩小范围。');
    numbers=[numbers first:last]; %#ok<AGROW>
end
numbers=unique(numbers,'stable');
assert(~isempty(numbers),'tucam_app:FRSumNumbers','请填写编号，例如5-10。');
end

function [file,variable,isFigure]=findArchive(folder)
file=''; variable=''; isFigure=false;
names={'OD_FR.mat','FR.mat'};
for k=1:numel(names)
    candidate=fullfile(folder,names{k});
    if ~isfile(candidate), continue; end
    info=whos('-file',candidate); available={info.name};
    for field={'OD_processed','OD_FR','OD'}
        if ismember(field{1},available)
            file=candidate; variable=field{1}; return
        end
    end
    error('tucam_app:FRSumVariable','%s中没有OD_processed、OD_FR或OD矩阵。',candidate);
end
% Some early data only retained native FIGs, which still contain floating
% point OD. Read the static HG structure; never open/execute the figure.
for name={'OD_FR.fig','FR.fig'}
    candidate=fullfile(folder,name{1});
    if isfile(candidate), file=candidate; isFigure=true; return; end
end
% New captures retain this numeric archive even when PNG/FIG saving is off.
candidate=fullfile(folder,'OD_quality_1.mat');
if isfile(candidate)
    [isFR,known]=frStatus(candidate);
    if known && isFR
        info=whos('-file',candidate);
        if ismember('OD_processed',{info.name})
            file=candidate; variable='OD_processed';
        end
    end
end
end

function [isFR,known]=frStatus(file)
isFR=false; known=false;
if ~isfile(file), return; end
info=whos('-file',file);
if ~ismember('quality',{info.name}), return; end
loaded=load(file,'quality'); q=loaded.quality;
if ~isstruct(q)||~isscalar(q), return; end
if isfield(q,'fringeRequested') && isscalar(q.fringeRequested)
    known=true; isFR=logical(q.fringeRequested);
    if ~isFR, return; end
end
if isfield(q,'fringeAccepted') && isscalar(q.fringeAccepted)
    known=true; isFR=logical(q.fringeAccepted);
elseif isfield(q,'processingMethod')
    method=string(q.processingMethod);
    if isscalar(method) && any(method==["legacy-log-reference","pca-log-reference"])
        known=true; isFR=true;
    end
end
end

function value=readFigureData(file)
info=whos('-file',file);
assert(ismember('hgS_070000',{info.name}),'tucam_app:FRSumFigure', ...
    '无法从此旧FIG静态读取OD，请提供FR的MAT数据：%s',file);
loaded=load(file,'-mat','hgS_070000');
images=collectImages(loaded.hgS_070000);
assert(numel(images)==1,'tucam_app:FRSumFigure', ...
    '旧FIG中找到%d幅可用OD矩阵，无法唯一选择：%s',numel(images),file);
value=images{1};
end

function images=collectImages(node)
images={};
if ~isstruct(node), return; end
for k=1:numel(node)
    item=node(k);
    if isfield(item,'type') && strcmp(item.type,'image') && isfield(item,'properties')
        p=item.properties;
        if isfield(p,'CData') && isfloat(p.CData) && isreal(p.CData) && ...
                ismatrix(p.CData) && numel(p.CData)>1 && ...
                isfield(p,'CDataMapping') && strcmp(p.CDataMapping,'scaled')
            images{end+1}=p.CData; %#ok<AGROW>
        end
    end
    if isfield(item,'children')
        children=collectImages(item.children); images=[images children]; %#ok<AGROW>
    end
end
end

function [geometry,source]=captureGeometry(root,date,number,shape)
geometry=[]; source='';
file=fullfile(root,'original',date,num2str(number),'capture_metadata.json');
if ~isfile(file), return; end
try
    metadata=jsondecode(fileread(file));
    if isfield(metadata,'actual_settings'), settings=metadata.actual_settings;
    elseif isfield(metadata,'settings'), settings=metadata.settings;
    else, return; end
    if ~isfield(settings,'roi'), return; end
    roi=settings.roi; fields={'nHOffset','nVOffset','nWidth','nHeight'};
    if ~all(isfield(roi,fields)), return; end
    values=cellfun(@(x)double(roi.(x)),fields);
    if all(isfinite(values)) && isequal(values(3:4),[shape(2) shape(1)])
        geometry=values; source='capture_metadata.roi';
    end
catch
    % Missing/old provenance does not turn this auxiliary view into a new
    % measurement. The caller explicitly reports unverifiable crop origins.
end
end

function text=numberList(numbers)
text=strjoin(cellstr(string(numbers)),',');
end
