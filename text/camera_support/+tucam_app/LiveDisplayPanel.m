classdef LiveDisplayPanel < handle
    % View-only controls. Never changes TIFFs, OD arrays, or fit masks.
    properties
        App
        EdgeWhiteningCheckBox
        Results={}
        WarningMessages={}
        WarningIssued=false
        WarningCount=0
        LastResultInfo=struct()
    end
    methods
        function object=LiveDisplayPanel(app)
            object.App=app;
            % Native App Designer control; callback remains editable in MLAPP.
            object.EdgeWhiteningCheckBox=app.WhiteEdgesCheckBox;
            allAxes=object.imageAxes();
            for k=1:numel(allAxes), tucam_app.cleanImageAxes(allAxes{k}); end
            setappdata(app.UIFigure,'ODWarningCount',0);
        end

        function allAxes=imageAxes(object)
            app=object.App;
            allAxes={app.image1,app.image2,app.image3, ...
                app.image10,app.image11,app.image12, ...
                app.image19,app.image20,app.image21, ...
                app.image4,app.image13,app.image22};
        end

        function beginSequence(object)
            object.Results={};
            object.WarningMessages={}; object.WarningIssued=false;
            app=object.App;
            allAxes=object.imageAxes();
            for k=1:numel(allAxes)
                ax=allAxes{k}; object.hideAxes(ax);
                ax.Color=[0.6 0.6 0.6]; ax.Visible='off';
            end
            table=app.UITable.Data;
            if ~isempty(table), table(:,2:end)={NaN}; app.UITable.Data=table; end
        end

        function applyLiveResult(object,result)
            % Worker results own their acquisition/processing parameter snapshot.
            % Displaying an older result must never rewrite the current ROI inputs.
            assert(isstruct(result) && isscalar(result) && isfield(result,'plots'), ...
                'tucam_snr:LiveResult','A result struct with a plots cell is required.');
            assert(iscell(result.plots),'tucam_snr:LiveResult','result.plots must be a cell.');
            app=object.App;
            object.Results=result.plots;
            for k=1:numel(object.Results)
                if isempty(object.Results{k}), continue; end
                item=object.Results{k};
                if ~isfield(item,'fringeRequested')
                    if isfield(result,'fringeRequested'), item.fringeRequested=logical(result.fringeRequested);
                    else, item.fringeRequested=false; end
                end
                object.Results{k}=item;
            end
            % Max Pixel is raw ADU across the three displayed raw frames.
            % OD/FR/fit arrays use OD units and keep their own color limits.
            limit=1;
            rawNames={'atomRaw','probeRaw','darkRaw'};
            displayedMaxima=[];
            for k=1:numel(rawNames)
                if isfield(result,rawNames{k}) && ~isempty(result.(rawNames{k}))
                    rawImage=result.(rawNames{k});
                    displayedMaxima(end+1)=double(max(rawImage(:))); %#ok<AGROW>
                end
            end
            if ~isempty(displayedMaxima)
                maxPixel=max(displayedMaxima);
                limit=max(1,maxPixel);
                app.MaxPixelTextArea.Value=num2str(maxPixel);
            elseif isfield(result,'maxPixel') && isscalar(result.maxPixel) && isfinite(result.maxPixel)
                % Compatibility fallback for results without raw preview arrays.
                limit=max(1,double(result.maxPixel));
                app.MaxPixelTextArea.Value=num2str(result.maxPixel);
            end
            rawAxes={app.image1,app.image2,app.image3};
            for k=1:3
                if isfield(result,rawNames{k}) && ~isempty(result.(rawNames{k}))
                    object.showPlainImage(rawAxes{k},result.(rawNames{k}),[0 limit],true);
                else
                    object.hideAxes(rawAxes{k});
                end
            end
            object.refresh();
            fitAxes={app.image4,app.image13,app.image22};
            limits=tucam_app.odColorLimits(app);
            for k=1:3
                if k<=numel(object.Results) && ~isempty(object.Results{k}) && ...
                        isfield(object.Results{k},'fitImage') && ~isempty(object.Results{k}.fitImage)
                    object.showPlainImage(fitAxes{k},object.Results{k}.fitImage,limits,false);
                else
                    object.hideAxes(fitAxes{k});
                end
            end
            if isfield(result,'columnNames'), app.UITable.ColumnName=result.columnNames; end
            if isfield(result,'tableData'), app.UITable.Data=result.tableData; end
            info=struct();
            for name={'id','groupNumber','timings'}
                if isfield(result,name{1}), info.(name{1})=result.(name{1}); end
            end
            object.LastResultInfo=info;
            % The native queue callback owns log messages and acquisition state.
            % No drawnow/fetchOutputs, SDK access, archive work or ROI input writes.
        end

        function setResult(object,index,raw,processed,quality,fringeRequested)
            if ~isfield(quality,'displayOptions'), quality.displayOptions=object.currentDisplayOptions(); end
            object.Results{index}=struct('raw',raw,'processed',processed, ...
                'quality',quality,'fringeRequested',fringeRequested);
            object.refresh();
            statusMessage=quality.statusMessage;
            insufficientROI=min(quality.validROIFraction,quality.goodIlluminationROIFraction)<.95;
            if ~quality.diagnosticOnly && insufficientROI
                statusMessage=[quality.statusMessage,' ROI照明门限不足，原子数未定量。'];
            end
            if isfield(quality,'warningMessages')
                messages=cellstr(string(quality.warningMessages));
                for k=1:numel(messages)
                    object.WarningMessages{end+1}=sprintf('原子帧%d：%s',index,messages{k});
                end
            elseif quality.diagnosticOnly || insufficientROI
                object.WarningMessages{end+1}=sprintf('原子帧%d：%s',index,statusMessage);
            end
        end

        function options=currentDisplayOptions(object)
            applied=logical(object.EdgeWhiteningCheckBox.Value);
            options=struct('displayMode','完整诊断OD', ...
                'edgeWhiteningRequested',logical(object.EdgeWhiteningCheckBox.Value), ...
                'edgeWhiteningApplied',applied);
        end

        function finishSequence(object)
            % ROI/weak-light messages are logged, never shown in a dialog.
            if object.WarningIssued || isempty(object.WarningMessages), return; end
            messages=unique(object.WarningMessages,'stable');
            message=strjoin(messages,newline);
            object.WarningIssued=true;
            setappdata(object.App.UIFigure,'ODLastWarning',message);
            setappdata(object.App.UIFigure,'ODWarningCount',0);
            setappdata(object.App.UIFigure,'ODWarningIsModal',false);
            object.App.TextArea.Value=[object.App.TextArea.Value; ...
                {['[图像提示] ',strjoin(messages,'；')]}];
        end

        function refresh(object)
            app=object.App;
            rawAxes={app.image10,app.image11,app.image12};
            frAxes={app.image19,app.image20,app.image21};
            limits=tucam_app.odColorLimits(app);
            for k=1:3
                if k>numel(object.Results) || isempty(object.Results{k})
                    object.hideAxes(rawAxes{k}); object.hideAxes(frAxes{k});
                    continue
                end
                item=object.Results{k};
                object.draw(rawAxes{k},item.raw,item.quality,limits,true);
                if item.fringeRequested
                    object.draw(frAxes{k},item.processed,item.quality,limits,false);
                else
                    object.hideAxes(frAxes{k});
                end
            end
            fitAxes={app.image4,app.image13,app.image22};
            for k=1:min(3,numel(object.Results))
                item=object.Results{k};
                if ~isempty(item) && isfield(item,'fitImage') && ~isempty(item.fitImage)
                    ax=fitAxes{k};
                    if ~isequal(ax.CLim,limits), ax.CLim=limits; end
                end
            end
        end

        function draw(object,ax,OD,quality,limits,showROI,viewOptions)
            if nargin<7, viewOptions=object.currentDisplayOptions(); end
            tucam_app.renderLiveDiagnosticView(ax,OD,quality, ...
                viewOptions.displayMode,limits,viewOptions.edgeWhiteningRequested, ...
                false);
            if showROI
                r=quality.roi;
                roiHandle=getappdata(ax,'tucamAtomExclusionROIHandle');
                position=[r(1)-0.5 r(3)-0.5 r(2)-r(1)+1 r(4)-r(3)+1];
                if isempty(roiHandle) || ~isgraphics(roiHandle,'rectangle')
                    roiHandle=rectangle('Parent',ax,'Position',position, ...
                        'EdgeColor',[1 .8 0],'LineWidth',.8,'Tag','AtomExclusionROI', ...
                        'HitTest','off','PickableParts','none');
                    setappdata(ax,'tucamAtomExclusionROIHandle',roiHandle);
                else
                    roiHandle.Position=position; roiHandle.Visible='on';
                end
            else
                roiHandle=getappdata(ax,'tucamAtomExclusionROIHandle');
                if ~isempty(roiHandle) && isgraphics(roiHandle), roiHandle.Visible='off'; end
            end
        end

        function hideAxes(~,ax)
            % Keep reusable image/rectangle objects; an unused slot is blank.
            children=allchild(ax);
            if ~isempty(children), set(children,'Visible','off'); end
            ax.Visible='off';
        end

        function showPlainImage(~,ax,imageIn,limits,isRaw)
            validateattributes(imageIn,{'numeric'},{'real','2d','nonempty'});
            cache=getappdata(ax,'tucamPlainImageCache');
            if isempty(cache) || ~isstruct(cache) || ~isfield(cache,'image') || ...
                    ~isgraphics(cache.image,'image')
                delete(allchild(ax));
                h=image('Parent',ax,'CData',imageIn,'CDataMapping','scaled', ...
                    'HitTest','off','PickableParts','none','Tag','tucamLivePlainImage');
                cache=struct('image',h,'size',[0 0],'isRaw',~isRaw);
                tucam_app.cleanImageAxes(ax);
                ax.YDir='reverse'; ax.DataAspectRatio=[1 1 1];
            end
            h=cache.image;
            h.CData=imageIn; h.AlphaData=double(isfinite(imageIn)); h.Visible='on';
            [rows,cols]=size(imageIn);
            if ~isequal(cache.size,[rows cols])
                h.XData=[1 cols]; h.YData=[1 rows];
                ax.XLim=[.5 cols+.5]; ax.YLim=[.5 rows+.5];
                cache.size=[rows cols];
            end
            if cache.isRaw~=isRaw
                colormap(ax,jet(256));
                cache.isRaw=isRaw;
            end
            if ~isequal(ax.CLim,limits), ax.CLim=limits; end
            ax.Visible='off'; ax.Color=[.6 .6 .6];
            setappdata(ax,'tucamPlainImageCache',cache);
        end

        function archive(object,index,folder)
            item=object.Results{index};
            OD_processed=item.processed; %#ok<NASGU>
            save(fullfile(folder,'OD_FR.mat'),'OD_processed','-mat');
            f=figure('Visible','off','Color',[.6 .6 .6]);
            cleanup=onCleanup(@()close(f));
            ax=axes(f);
            limits=tucam_app.odColorLimits(object.App);
            viewOptions=item.quality.displayOptions;
            object.draw(ax,item.raw,item.quality,limits,true,viewOptions);
            tucam_app.prepareImageExport(ax);
            tucam_app.saveVisibleFigure(f,fullfile(folder,'OD_with_ROI.fig'));
            print(f,fullfile(folder,'OD_with_ROI.png'),'-dpng','-r200');
            if item.fringeRequested
                object.draw(ax,item.processed,item.quality,limits,false,viewOptions);
                tucam_app.prepareImageExport(ax);
                tucam_app.saveVisibleFigure(f,fullfile(folder,'OD_FR.fig'));
                print(f,fullfile(folder,'OD_FR.png'),'-dpng','-r200');
            end
            tucam_app.renderLiveDiagnosticView(ax,item.raw,item.quality,'完整诊断OD',limits,false,false);
            tucam_app.prepareImageExport(ax);
            print(f,fullfile(folder,'OD_diagnostic_full.png'),'-dpng','-r200');
        end

        function archiveFit(~,imageFit,folder)
            f=figure('Visible','off'); cleanup=onCleanup(@()close(f));
            [rows,cols]=size(imageFit);
            ax=axes(f); imagesc(ax,[1 cols],[1 rows],imageFit); axis(ax,'image');
            xlim(ax,[.5 cols+.5]); ylim(ax,[.5 rows+.5]);
            colormap(ax,jet(256)); tucam_app.prepareImageExport(ax);
            tucam_app.saveVisibleFigure(f,fullfile(folder,'OD_fit_2D.fig'));
            % Write the full fitted array with the same color mapping. This
            % avoids renderer-dependent cropping of annotation-free images.
            limits=ax.CLim; map=colormap(ax); count=size(map,1);
            indices=fix((double(imageFit)-limits(1))/diff(limits)*count)+1;
            indices(isnan(indices))=1; indices=min(count,max(1,indices));
            imwrite(ind2rgb(indices,map),fullfile(folder,'OD_fit_2D.png'));
        end
    end
end


