function [ODcandidate, modelQC] = legacyFringe(A, L, roi)
%LEGACYFRINGE Reproduce the original log-reference fringe reconstruction.
% A is the double, dark-subtracted atom image; L contains the corresponding
% double, dark-subtracted reference images. ROI=[xmin xmax ymin ymax] is the
% atom exclusion rectangle, including both endpoints. This helper deliberately
% preserves the original arithmetic and <=0 clipping. The caller owns the
% reliable-pixel mask, weak-light diagnostics, and quantitative validity rules.
% No cached normal matrix, power offset, PCA, ridge, or acceptance gate is used.

validateattributes(A, {'double'}, {'real','finite','2d','nonempty'}, mfilename, 'A');
validateattributes(L, {'double'}, {'real','finite','nonempty'}, mfilename, 'L');
assert(ndims(L)<=3 && size(L,1)==size(A,1) && size(L,2)==size(A,2), ...
    'Absorption:LegacySize','Atom and reference image sizes must match.');
validateattributes(roi, {'numeric'}, {'real','finite','integer','vector','numel',4,'positive'}, ...
    mfilename, 'roi');
roi=double(roi(:)');
[M,N]=size(A);
assert(roi(1)<=roi(2) && roi(2)<=N && roi(3)<=roi(4) && roi(4)<=M, ...
    'Absorption:LegacyROI','Atom exclusion ROI must be ordered and inside the image.');
numberofbg=size(L,3);

temp_atom=A;
temp_atom(temp_atom<=0)=1;
imageatom=log(temp_atom);
imagelight=zeros(M,N,numberofbg);
for i=1:numberofbg
    temp_l=L(:,:,i);
    temp_l(temp_l<=0)=1;
    imagelight(:,:,i)=log(temp_l);
end

x1=roi(1); x2=roi(2); y1=roi(3); y2=roi(4);
mask=ones(M,N);
mask(y1:y2,x1:x2)=0;
maskedAtom=mask.*imageatom;
B=mask.*imagelight;

% Keep the original pairwise sum order; do not replace with a matrix product.
Bmatrix=zeros(numberofbg,numberofbg);
for i=1:1:numberofbg
    for j=1:1:i
        Bmatrix(i,j)=sum(sum(B(:,:,i).*B(:,:,j)));
        Bmatrix(j,i)=Bmatrix(i,j);
    end
end
b=zeros(1,numberofbg);
for i=1:1:numberofbg
    b(i)=sum(sum(maskedAtom.*B(:,:,i)));
end
c=Bmatrix\b';
q=zeros(M,N,numberofbg);
for i=1:1:numberofbg
    q(:,:,i)=c(i)*imagelight(:,:,i);
end
lightbackground=sum(q,3);

ODcandidate=lightbackground-imageatom;
ODcandidate(isnan(ODcandidate))=0;
ODcandidate(isinf(ODcandidate))=5.4;

modelQC=struct('algorithm','legacy', ...
    'coefficients',c,'normalMatrixRCond',rcond(Bmatrix), ...
    'normalMatrixCondition',cond(Bmatrix),'normalMatrixRank',rank(Bmatrix), ...
    'finiteCoefficients',all(isfinite(c)),'coefficientL1Norm',norm(c,1), ...
    'referenceCount',numberofbg,'roi',roi, ...
    'backgroundPixelCount',nnz(mask), ...
    'clampedAtomPixelCount',nnz(A<=0), ...
    'clampedReferencePixelCount',nnz(L<=0));
end
