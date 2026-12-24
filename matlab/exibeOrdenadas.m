% Exibe as ordenadas discretas S4, S6, S8 e S16
clear; clc;

for i = [4,6,8,16]
% lê a matriz das ordenadas discretas: mu, eta, xi
ords = csvread(sprintf('ordenadas_%2d.csv', i));
[M,~] = size(ords);

ox(1:M) = 1; oy(1:M) = 1;           % origem dos M vetores
c = ords(:,1)'; s = ords(:,2)';     % componentes x,y dos vetores
H = sqrt(c.^2 + s.^2);              % comprimento dos vetores
c = c ./ H; s = s ./ H;             % normaliza os vetores
mu = ords(:,1)'; eta = ords(:,2)'; 	% componentes x,y dos vetores

%cria a figura, limpa a figura e delimita a área de visão
h = figure(i); clf(i); view(2); axis equal; axis([0, 2, 0, 2]);
set(h,'WindowStyle','docked');
box on;
hold on; % desenha os vetores normalizados no fundo
quiver(ox, oy, c, s, 0.8, 'color', [0.75, 0.75, 0.75], 'MaxHeadSize', 0.0);
hold on; % desenha os vetores da quadratura por cima
quiver(ox, oy, mu, eta, 0.8, 'color', [0, 0, 1], 'MaxHeadSize', 0.0);

%pinta de vermelho os vetores de mesma direção mas menor magnitude
if M == 144
    quiver(ox(13), oy(13), mu(13), eta(13), 0.8, 'color', [0, 1, 0], 'MaxHeadSize', 0.0);
    quiver(ox(5), oy(5), mu(5), eta(5), 0.8, 'color', [1, 0.5, 0], 'MaxHeadSize', 0.0);
end
if M == 24 || M == 40 || M == 144
    quiver(ox(1), oy(1), mu(1), eta(1), 0.8, 'color', [1, 0, 0], 'MaxHeadSize', 0.0);
end

end % fim do loop





