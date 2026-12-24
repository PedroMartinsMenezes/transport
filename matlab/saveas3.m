%Salva a figura no formato e dimensões informados
function saveas3(fig, filename, formattype, width, height, boxSize)

    fig.Units = 'centimeters';
    fig.PaperUnits = 'centimeters';
    
    %define o tamanho da figura. a caixa da figura terá tamanho menor.
    fig.PaperSize = [width height];
    fig.PaperPosition = [0 0 width height];
    
    print(filename, sprintf('-d%s', formattype), '-r0');
end