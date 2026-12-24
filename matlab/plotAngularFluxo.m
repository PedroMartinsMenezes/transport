function [h] = plotAngularFluxo(fig,t,c,s,CDX,CDY,VDX,VDY,HDX,HDY,CX,CY,VX,VY,HX,HY)
%cria a figura, limpa a figura e delimita o raio de visão
h = figure(fig); clf(fig); view(2); set(gcf,'color','w');
set(h,'WindowStyle','docked');
axis equal; 

box off;
axis off;

rectangle('Position',[0 0 2 2], 'LineWidth',3); % x y w h
rectangle('Position',[0 2 2 2], 'LineWidth',3); % x y w h
rectangle('Position',[0 4 2 2], 'LineWidth',3); % x y w h
rectangle('Position',[2 0 2 2], 'LineWidth',3); % x y w h
rectangle('Position',[2 2 2 2], 'LineWidth',3); % x y w h
rectangle('Position',[2 4 2 2], 'LineWidth',3); % x y w h
rectangle('Position',[4 0 2 2], 'LineWidth',3); % x y w h
rectangle('Position',[4 2 2 2], 'LineWidth',3); % x y w h
rectangle('Position',[4 4 2 2], 'LineWidth',3); % x y w h

%para cada uma das 12 direções
for i = 1 : length(t)
    %popula as incógnitas com a i-ésima direção
    CDX(:) = c(i); CDY(:) = s(i);
    VDX(:) = c(i); VDY(:) = s(i);
    HDX(:) = c(i); HDY(:) = s(i);
    % plota os 3 campos vetoriais (central, face vertical e horizontal)
    if (fig == 1)
    hold on
    quiver(CX, CY, CDX, CDY, 0.25, 'color', [0, 0,   0], 'linewidth',1.5) %black
    end
    if (fig == 2)
    hold on
    quiver(VX, VY, VDX, VDY, 0.25, 'color', [0, 0,   1], 'linewidth',1.5) %blue
    end
    if (fig == 3)
    hold on
    quiver(HX, HY, HDX, HDY, 0.25, 'color', [0, 0.5, 0], 'linewidth',1.5) %green
    end
    %axis([-1, 7, -1, 7]);
end
end

