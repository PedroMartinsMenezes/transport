% Plota o esférico harmônico 2D Ylm em N direções
function [h] = plotSH2D(l, m, N)
    Ylm = @(t) ones(1, length(t)); % Esférico Harmônico 2D
    if l == 1 && m == 0
        Ylm = @(t) sqrt(3/(4*pi)) .* cos(t);
    elseif l == 1 && m == 1
        Ylm = @(t) -sqrt(3/(4*pi)) .* sin(t);
    elseif l == 2 && m == 0
        Ylm = @(t) sqrt(5/(16*pi)) .* (3*cos(t).^2-1);
    elseif l == 2 && m == 1
        Ylm = @(t) -sqrt(15/(4*pi)) .* (cos(t).*sin(t));
    elseif l == 2 && m == 2
        Ylm = @(t) sqrt(15/(16*pi)) .* (2*sin(t).^2+cos(t).^2-1);
    elseif l == 3 && m == 0
        Ylm = @(t) sqrt(7/(16*pi)) .* (5*cos(t).^3-3*cos(t));
    elseif l == 3 && m == 1
        Ylm = @(t) sqrt(21/(32*pi)) .* (-5*cos(t).^2.*sin(t)+sin(t));
    elseif l == 3 && m == 2
        Ylm = @(t) sqrt(105/(16*pi)) .* cos(t).*(2*sin(t).^2+cos(t).^2-1);
    elseif l == 3 && m == 3
        Ylm = @(t) sqrt(35/(32*pi)) .* (3*sin(t).*(1-cos(t).^2-sin(t).^2)-sin(t).^3);
    end
    if nargin < 3
        N = 80; 
    end
    %define o número da figura
    if l > 0 && m >= 0, F = l*10+m; else, F = 1; end
    t = (0:N-1) * (2*pi/N); 	% ângulos entre 0 e 2pi dos M vetores
    ox(1:N) = 1; oy(1:N) = 1;	% origem dos M vetores
    c = cos(t); s = sin(t); 	% componentes x,y dos vetores
    u = t-pi/2;              	% posicionando àngulo 0 no norte
    v = Ylm(u);                 % valores de Ylm (positivos e negativos)
    V = abs(v);                 % valores de Ylm sempre positivos

    %cria a figura, limpa a figura e delimita a área de visão
    h = figure(F); clf(F); view(2); axis equal; axis([0, 2, 0, 2]);
    set(h,'WindowStyle','docked');
    box on;
    xlabel('X'); 
	ylabel('Z');
    set(get(gca,'ylabel'),'rotation',0);
    title(sprintf('Y_%d^%d', l, m));

    %plota as direções em cinza
    hold on;
    quiver(ox, oy, c, s, 0.8, 'color', [0.75, 0.75, 0.75], 'MaxHeadSize', 0.0); 
    oxn = ox(v<0); oyn = oy(v<0); vn = V(v<0); vxn = c(v<0); vyn = s(v<0); 
    %plota as intensidades negativas em verde
    hold on;
    quiver(oxn, oyn, vxn.*vn, vyn.*vn, 0.8, 'color', [0, 0.75, 0], 'MaxHeadSize', 0.0);
    vp = V(v>=0); cp = c(v>=0); sp = s(v>=0); oxp = ox(v>=0); oyp = oy(v>=0);
    %plota as intensidades positivas em azul
    hold on;
    quiver(oxp, oyp, cp.*vp, sp.*vp, 0.8, 'color', [0, 0, 1], 'MaxHeadSize', 0.0);
end

