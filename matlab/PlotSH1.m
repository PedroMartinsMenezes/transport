% Exibe as intensidades de cada direção espalhada no plano
clear; clc;

M = 4*20;                           % total de direções
t = (0:M-1) * (2*pi/M);             % ângulos entre 0 e 2pi dos M vetores 
ox(1:M) = 1; oy(1:M) = 1;           % origem dos M vetores
c = cos(t); s = sin(t);             % componentes x,y dos vetores
t = t-pi/2;
v = cos(t);  % intensidades dos vetores
V = abs(v);       % módulo das intensidades dos vetores


%cria a figura, limpa a figura e delimita a área de visão
h = figure(1); clf(1); view(2); axis equal; axis([0, 2, 0, 2]);
set(h,'WindowStyle','docked');
box on;

%desenhando todas as direções de uma vez
if 1
    hold on;
    quiver(ox, oy, c, s, 0.8, 'color', [0.75, 0.75, 0.75], 'MaxHeadSize', 0.0); 
    hold on;
    vn = V(v<0); cn = c(v<0); sn = s(v<0); oxn = ox(v<0); oyn = oy(v<0);
    quiver(oxn, oyn, cn.*vn, sn.*vn, 0.8, 'color', [0, 0.75, 0], 'MaxHeadSize', 0.0);
    vp = V(v>=0); cp = c(v>=0); sp = s(v>=0); oxp = ox(v>=0); oyp = oy(v>=0);
    quiver(oxp, oyp, cp.*vp, sp.*vp, 0.8, 'color', [0, 0, 1], 'MaxHeadSize', 0.0);
else
    %desenhando uma direção de cada vez (incompleto)
    for i = 1 : length(t)
        hold on;
        quiver(1, 1, c(i), s(i), 0.8, 'color', [0.75, 0.75, 0.75], 'MaxHeadSize', 0.0); 
        hold on; 
        if v(i) < 0
            quiver(1, 1, -c(i)*v(i), -s(i)*v(i), 0.8, 'color', [0, 0.75, 0], 'MaxHeadSize', 0.0);
        else
            quiver(1, 1, c(i)*v(i), s(i)*v(i), 0.8, 'color', [0, 0, 1], 'MaxHeadSize', 0.0);
        end
         
    end
end
disp('fim');
%salva a figura em PNG
hold off
saveas3(h, '..\..\..\..\Latex\figuras\Y10', 'pdf', 12, 12);

