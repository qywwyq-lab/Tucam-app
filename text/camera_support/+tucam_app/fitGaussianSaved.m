function [Amp,x0,y0,sigX,sigY,theta,offset,resnorm,fit_img,diagnostics] = fitGaussianSaved(Z)
    % Bounded multi-start fit. Same six-parameter Gaussian + constant and signed
    % finite input pixels as current Gauss2D_Internal. No OD pixel is edited.
    % A convolution is used ONLY to choose starting locations, not as fit data.
    Z=double(Z); [M,N]=size(Z); [X,Y]=meshgrid(1:N,1:M); valid=isfinite(Z);
    Amp=NaN; x0=NaN; y0=NaN; sigX=NaN; sigY=NaN; theta=0; offset=NaN;
    resnorm=NaN; fit_img=[];
    diagnostics=struct('status','not_run','accepted',false,'model','axis-aligned Gaussian + constant', ...
        'inputPixels',nnz(valid),'smoothedFitData',false,'exitflag',NaN,'message','');
    if nnz(valid)<25, diagnostics.status='too_few_finite_pixels'; return; end
    x=X(valid); y=Y(valid); z=Z(valid);
    xlo=min(x); xhi=max(x); ylo=min(y); yhi=max(y); w=xhi-xlo+1; h=yhi-ylo+1;
    if w<5||h<5, diagnostics.status='roi_too_small'; return; end
    b0=median(z); scale=max([std(z),max(z)-b0,1e-3]);
    limits=[xlo xhi ylo yhi 1 max(2,w/2) 1 max(2,h/2)];
    % A Gaussian matched scale is used only for coarse localization. All signed
    % pixels, including negative OD and isolated extremes, enter the objective.
    k=-5:5; kernel=exp(-k.^2/(2*3^2)); kernel=kernel/sum(kernel);
    v=Z; v(~valid)=0;
    sm=conv2(conv2(v,kernel,'same'),kernel','same');
    wt=conv2(conv2(double(valid),kernel,'same'),kernel','same');
    sm=sm./max(wt,eps); sm(~valid|wt<0.7)=-Inf;
    [~,im]=max(sm(:)); [seedY,seedX]=ind2sub(size(Z),im);
    seedAmp=max(sm(im)-b0,max(z)-b0)/2; seedAmp=max(seedAmp,scale/10);
    % Four starts include both localized narrow/broad seeds and ROI center.
    starts=[seedX seedY max(2,w/6) max(2,h/6); ...
            seedX seedY max(2,w/12) max(2,h/12); ...
            (xlo+xhi)/2 (ylo+yhi)/2 max(2,w/6) max(2,h/6); ...
            seedX seedY max(2,w/8) max(2,h/20)];
    opts=optimset('Display','off','MaxFunEvals',6000,'MaxIter',4000,'TolX',1e-5,'TolFun',1e-9);
    runs=repmat(struct('parameters',[],'objective',NaN,'exitflag',NaN,'functionEvaluations',NaN,'iterations',NaN),size(starts,1),1); pfit=[]; best=Inf;
    for n=1:size(starts,1)
        st=starts(n,:); p0=[seedAmp st(1) st(2) st(3) st(4) b0];
        u0=encode(p0,limits,scale,b0);
        objective=@(u) sum(((z-model(decode(u,limits,scale,b0),x,y))/scale).^2);
        [u,f,flag,op]=fminsearch(objective,u0,opts); p=decode(u,limits,scale,b0);
        runs(n)=struct('parameters',p,'objective',f,'exitflag',flag, ...
            'functionEvaluations',op.funcCount,'iterations',op.iterations);
        if flag>0 && isfinite(f)&&f<best, best=f; pfit=p; bestIndex=n; end
    end
    diagnostics.starts=starts; diagnostics.seedCenter=[seedX seedY]; diagnostics.runs=runs;
    if isempty(pfit), diagnostics.status='optimization_not_converged'; return; end
    p=pfit; Amp=p(1); x0=p(2); y0=p(3); sigX=p(4); sigY=p(5); offset=p(6);
    residual=z-model(p,x,y); resnorm=sum(residual.^2); fit_img=model(p,X,Y);
    diagnostics.exitflag=runs(bestIndex).exitflag; diagnostics.bestStart=bestIndex;
    diagnostics.parameters=p; diagnostics.residualRMS=sqrt(mean(residual.^2));
    diagnostics.roi=[xlo xhi ylo yhi];
    diagnostics.roiGaussianFraction=.25*(erf((xhi+.5-x0)/(sqrt(2)*sigX))-erf((xlo-.5-x0)/(sqrt(2)*sigX))) ...
        *(erf((yhi+.5-y0)/(sqrt(2)*sigY))-erf((ylo-.5-y0)/(sqrt(2)*sigY)));
    e=exp(-((x-x0).^2/(2*sigX^2)+(y-y0).^2/(2*sigY^2))); g=Amp*e;
    J=[e, g.*(x-x0)/sigX^2, g.*(y-y0)/sigY^2, ...
        g.*(x-x0).^2/sigX^3,g.*(y-y0).^2/sigY^3,ones(size(x))];
    Jn=J./max(sqrt(sum(J.^2,1)),eps);
    diagnostics.normalizedJacobianRCond=rcond(Jn'*Jn);
    covp=pinv(J'*J)*(resnorm/max(1,numel(z)-6));
    diagnostics.amplitudeSE=sqrt(max(0,covp(1,1)));
    diagnostics.amplitudeToResidual= Amp/max(diagnostics.residualRMS,eps);
    diagnostics.amplitudeFitSNR=Amp/max(diagnostics.amplitudeSE,eps);
    % Formal covariance is a numerical diagnostic, not calibrated uncertainty:
    % residual fringes correlate pixels, so this alone cannot certify atom count.
    diagnostics.relativeFitIntegralSE=NaN;
    if all(isfinite(covp(:)))
     dI=[sigX*sigY,0,0,Amp*sigY,Amp*sigX,0];
     diagnostics.relativeFitIntegralSE=sqrt(max(0,dI*covp*dI'))/max(Amp*sigX*sigY,eps);
    end
    same=[]; for n=1:numel(runs)
     if runs(n).exitflag>0 && runs(n).objective<=best*(1+1e-4)+1e-8
      p1=runs(n).parameters; same(end+1)=p1(1)*p1(4)*p1(5); %#ok<AGROW>
     end
    end
    diagnostics.nearBestStarts=numel(same);
    diagnostics.nearBestIntegralSpread=(max(same)-min(same))/max(Amp*sigX*sigY,eps);
    margin=min([x0-xlo,xhi-x0,y0-ylo,yhi-y0]);
    boundary=margin<1 || sigX<1.05 || sigY<1.05 || sigX>.98*limits(6) || sigY>.98*limits(8);
    diagnostics.boundary=boundary;
    if ~all(isfinite([p,covp(:)',diagnostics.relativeFitIntegralSE])) || diagnostics.normalizedJacobianRCond<1e-8
     diagnostics.status='singular_or_nonfinite_fit';
    elseif boundary
     diagnostics.status='fit_hits_boundary';
    elseif diagnostics.roiGaussianFraction<.90
     diagnostics.status='cloud_not_enclosed';
    elseif diagnostics.amplitudeFitSNR<3 || diagnostics.relativeFitIntegralSE>.3
     diagnostics.status='poorly_identified_fit';
    elseif diagnostics.nearBestIntegralSpread>.05
     diagnostics.status='ambiguous_multiple_solutions';
    else
     diagnostics.status='numerically_valid'; diagnostics.accepted=true;
    end
    function modelOut=model(modelP,modelX,modelY)
    modelOut=modelP(1)*exp(-((modelX-modelP(2)).^2/(2*modelP(4)^2)+(modelY-modelP(3)).^2/(2*modelP(5)^2)))+modelP(6);
    end
    function decodedP=decode(encodedU,limDecode,scaleDecode,biasDecode)
    logisticDecode=@(argDecode) 1./(1+exp(-max(-40,min(40,argDecode))));
    decodedP=[scaleDecode*exp(max(-40,min(40,encodedU(1)))), ...
     limDecode(1)+(limDecode(2)-limDecode(1))*logisticDecode(encodedU(2)), ...
     limDecode(3)+(limDecode(4)-limDecode(3))*logisticDecode(encodedU(3)), ...
     limDecode(5)+(limDecode(6)-limDecode(5))*logisticDecode(encodedU(4)), ...
     limDecode(7)+(limDecode(8)-limDecode(7))*logisticDecode(encodedU(5)),biasDecode+scaleDecode*encodedU(6)];
    end
    function encodedStart=encode(startP,limEncode,scaleEncode,biasEncode)
    logitEncode=@(argEncode) log(max(1e-5,min(1-1e-5,argEncode))./(1-max(1e-5,min(1-1e-5,argEncode))));
    encodedStart=[log(max(startP(1)/scaleEncode,1e-6)), ...
     logitEncode((startP(2)-limEncode(1))/(limEncode(2)-limEncode(1))), ...
     logitEncode((startP(3)-limEncode(3))/(limEncode(4)-limEncode(3))), ...
     logitEncode((startP(4)-limEncode(5))/(limEncode(6)-limEncode(5))), ...
     logitEncode((startP(5)-limEncode(7))/(limEncode(8)-limEncode(7))),(startP(6)-biasEncode)/scaleEncode];
    end

end
