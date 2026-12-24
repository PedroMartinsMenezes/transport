%function plotScatterAniso()
clear; clc;

path = '../entrada/test/Scatter2DIso.out.psiC.txt';
data = dlmread(path);

N = 40;
psi = data(1:40);
psi1 = data(41:80);

plot(psi);
hold on;
plot(psi1);

L = max(data);
M = length(psi);            % total de direções
t = (0:M-1)' * (2*pi/M);     % ângulos entre 0 e 2pi dos M vetores 
c = cos(t); s = sin(t);     % componentes x,y dos vetores

ox = zeros(M,1); oy = zeros(M,1);   % origem dos M vetores

%cria a figura, limpa a figura e delimita a área de visão
h = figure(1); clf(1); view(2); axis equal; axis([-L, L, -L, L]);
box on;

%desenhando todas as direções de uma vez
if 1
    hold on;
    vx = c .* psi1;
    vy = s .* psi1;        
    quiver(ox, oy, vx, vy, 1.0, 'color', [0, 0, 1], 'MaxHeadSize', 0.1);  
    
    hold on;
    vx = c .* psi;
    vy = s .* psi;
    quiver(ox, oy, vx, vy, 1.0, 'color', [0, 0, 0], 'MaxHeadSize', 0.1);        
else
    %desenhando uma direção de cada vez
    for i = 1 : length(t)      
        hold on;
        quiver(ox(i), oy(i), vx(i), vy(i), 1.0, 'color', [0, 0, 0]);    
    end
end
%salva a figura em PNG
hold off
%saveas(h, 'FluxosAngulares', 'png');

%end