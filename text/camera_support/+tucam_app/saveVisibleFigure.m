function saveVisibleFigure(fig,filename)
% Save a FIG that opens visibly, restoring caller visibility even on failure.
% Axes visibility, image data, color limits and annotations are untouched.
assert(isscalar(fig) && isgraphics(fig,'figure'), ...
    'tucam_snr:SaveVisibleFigure','Expected a valid scalar figure.');
originalVisibility=fig.Visible;
cleanup=onCleanup(@()restoreVisibility(fig,originalVisibility)); %#ok<NASGU>
fig.Visible='on';
% Do not drawnow: only the serialized figure needs the visible state.
savefig(fig,filename);
end

function restoreVisibility(fig,visibility)
if isgraphics(fig,'figure'), fig.Visible=visibility; end
end
