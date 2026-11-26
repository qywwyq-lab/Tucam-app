function [OD, noise_OD, SNRGain, x1, x2, y1, y2, countperpixel] = Optical_Density(dir, ODnumber, atomphoto, lightphoto, xmin, xmax, ymin, ymax)
    % 统一参数名为 xmin, xmax, ymin, ymax，防止内外传参混淆
    [x1, x2, y1, y2] = deal(xmin, xmax, ymin, ymax);
    
    % 建议使用 fullfile 拼接路径，兼容性更强
    image1 = imread(fullfile(dir, [num2str(ODnumber), '.tif']));
    image2 = imread(fullfile(dir, [num2str(atomphoto+1), '.tif']));
    image3 = imread(fullfile(dir, [num2str(atomphoto+lightphoto+1), '.tif']));
    
    % --- 关键修复 1：图像相减隐患 ---
    % 必须先转换为 double 再相减！如果在 uint16 状态下直接相减，
    % 暗背景噪声一旦比信号大一点点，就会变成极大的负数截断为 0，导致 OD 出现异常黑斑。
    image1 = im2double(image1(:, :, 1)) - im2double(image3(:, :, 1));
    image2 = im2double(image2(:, :, 1)) - im2double(image3(:, :, 1));
    
    % --- 关键修复 2：越界保护兜底 ---
    % 即使主程序做了限制，底层函数最好再加一层保护，防止 0 或越界引发静默崩溃
    [M, N] = size(image2);
    y_start = max(1, min(ymin, M));
    y_end   = max(1, min(ymax, M));
    x_start = max(1, min(xmin, N));
    x_end   = max(1, min(xmax, N));
    
    % --- 关键修复 3：修正 MATLAB 矩阵索引映射 (Y是行，X是列) ---
    countperpixel = mean(mean(image2(y_start:y_end, x_start:x_end)));
    
    % 计算 OD
    OD = log(image2 ./ image1);
    OD(isnan(OD)) = 0;
    OD(isinf(OD)) = 5.4;
    
    % 计算噪声
    noise_OD = sqrt(sum(sum((OD).^2))) / (M * N);
    SNRGain = 1;
    
end