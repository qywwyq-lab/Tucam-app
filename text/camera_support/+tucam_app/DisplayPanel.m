classdef DisplayPanel < handle
    % View-only controls. Never changes TIFFs, OD arrays, or fit masks.
    properties
        App
        EdgeWhiteningCheckBox
        Results={}
        WarningMessages={}
        WarningIssued=false
        WarningCount=0
    end
    methods
        function object=DisplayPanel(app)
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
                ax=allAxes{k}; cla(ax,'reset'); tucam_app.cleanImageAxes(ax);
                ax.Color=[0.6 0.6 0.6]; ax.Visible='off';
            end
            table=app.UITable.Data;
            if ~isempty(table), table(:,2:end)={NaN}; app.UITable.Data=table; end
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
            limits=[-0.1 max(0.01,double(app.scale.Value))];
            for k=1:min(3,numel(object.Results))
                item=object.Results{k};
                object.draw(rawAxes{k},item.raw,item.quality,limits,true);
                if item.fringeRequested
                    object.draw(frAxes{k},item.processed,item.quality,limits,false);
                else
                    cla(frAxes{k}); tucam_app.cleanImageAxes(frAxes{k});
                    frAxes{k}.Visible='off';
                end
            end
        end

        function draw(object,ax,OD,quality,limits,showROI,viewOptions)
            if nargin<7, viewOptions=object.currentDisplayOptions(); end
            tucam_app.renderDiagnosticView(ax,OD,quality, ...
                viewOptions.displayMode,limits,viewOptions.edgeWhiteningRequested, ...
                false);
            if showROI
                r=quality.roi;
                rectangle(ax,'Position',[r(1)-0.5 r(3)-0.5 r(2)-r(1)+1 r(4)-r(3)+1], ...
                    'EdgeColor',[1 .8 0],'LineWidth',.8,'Tag','AtomExclusionROI');
            end
        end

        function archive(object,index,folder)
            item=object.Results{index};
            OD_processed=item.processed; %#ok<NASGU>
            save(fullfile(folder,'OD_FR.mat'),'OD_processed','-mat');
            f=figure('Visible','off','Color',[.6 .6 .6]);
            cleanup=onCleanup(@()close(f));
            ax=axes(f);
            limits=[-0.1 max(0.01,double(object.App.scale.Value))];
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
            tucam_app.renderDiagnosticView(ax,item.raw,item.quality,'完整诊断OD',limits,false,false);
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
