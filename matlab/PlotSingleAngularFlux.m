% Exibe o fluxo angular de 40 direções numa posição (x,y)=(1,1)
clear; clc;

M = 40;                     % total de direções
t = (0:M-1) * (2*pi/M);     % ângulos entre 0 e 2pi dos M vetores 
c = cos(t); s = sin(t);     % componentes x,y dos vetores

ox(1:M) = 1; oy(1:M) = 1;   % origem dos M vetores
vx = c; vy = s;             % componentes dos M vetores unitários

%cria a figura, limpa a figura e delimita a área de visão
h = figure(3); clf(3); view(2); axis equal; axis([0, 2, 0, 2]);
set(h,'WindowStyle','docked');
box on;

%desenhando todas as direções de uma vez
if 1    
    hold on;
    quiver(ox, oy, vx, vy, 0.8, 'color', [0.2, 0.2,   1], 'MaxHeadSize', 0.1); 
else
    %desenhando uma direção de cada vez
    for i = 1 : length(t)      
        hold on;
        quiver(1, 1, vx(i), vy(i), 0.8, 'color', [0, 0, 0]);    
    end
end
%salva a figura em PNG
hold off
%saveas(h, 'FluxosAngulares', 'png');

