% Crop and save MatLAB figure as PDF
function savePDF(path)
    [filepath,name,ext] = fileparts(path);
    if ~isempty(filepath) && ~exist(filepath, 'dir')
        mkdir(filepath);
    end

    ax = gca;
    outerpos = ax.OuterPosition;
    ti = ax.TightInset; 
    left = outerpos(1) + ti(1);
    bottom = outerpos(2) + ti(2);
    ax_width = outerpos(3) - ti(1) - ti(3);
    ax_height = outerpos(4) - ti(2) - ti(4);
    
    ax.Position = [left bottom ax_width ax_height];

    fig = gcf;
    
    %define o tamanho da figura. a caixa da figura terá tamanho menor.
    width = 12;
    height = 12;
    fig.PaperSize = [width height];
    fig.PaperPosition = [0 0 width height];
    
    %fig.PaperPositionMode = 'auto';
    %fig_pos = ax.Position; %fig.PaperPosition;
    %fig.PaperSize = [fig_pos(3) fig_pos(4)];

    print(fig, '-dpdf', path);
end