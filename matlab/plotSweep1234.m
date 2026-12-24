% Exibe a varredura no quadrante q e salva as figuras na pasta dirPath
function plotSweep1234(dirPath)

L = 6;      %Largura total
w = L;      %Largura
h = L;      %Altura
N = 3;      %Resolução NxN da grade
hx = w/N;   %Intervalo X
hy = h/N;   %Intervalo Y
NF = 2*N;   %Número de frentes de varredura

for figNumber = 0:3
% cria a figura -----------------------------------------------------------
fig = figure(10+figNumber); clf(10+figNumber); 
set(fig,'WindowStyle','docked'); box off;
view(2); axis equal; set(gca,'XColor', 'none','YColor','none')
% define a área de visualização -------------------------------------------
dx = 0.3*hx; dy = 0.3*hy;
xmin=-dx; xmax=w+dx; ymin=-dy; ymax=h+dy;
axis([xmin, xmax, ymin, ymax]);
for q = 0 : figNumber
%define as frentes de varredura em X e Y ----------------------------------
if (q == 0 || q == 3), fx=0; else; fx=1; end
if (q == 0 || q == 1), fy=0; else; fy=1; end
%define as posições iniciais e finais de varredura ------------------------
sx = (-1)^fx; xbeg = fx*L + sx*hx/2;
sy = (-1)^fy; ybeg = fy*L + sy*hy/2;
a = [15,45,75]; mu = sx*cosd(a); eta = sy*sind(a);
% Para cada frente de verredura, uma figura diferente ---------------------
f = NF-1;
% ---------------------------------------------------------------------
hold on;
% Grade ---------------------------------------------------------------
[x,y] = meshgrid(0:hx:w, 0:hy:h); plot(x,y,'k'); plot(y,x,'k');
% Fonte fixa ----------------------------------------------------------
x0 = xbeg*[1 1 1]; y0 = ybeg*[1 1 1];
for n = 0 : N-1
    % fonte fixa face vertical
    xv = x0 - sx*hx/2; yv = y0 + n*sy*hy;
    plot(xv(1), yv(1), 'o', 'color','b', 'MarkerFaceColor','b');
    quiver(xv, yv, mu, eta, 0.4, 'color','b', 'MaxHeadSize',0.8);
    % fonte fixa face horizontal
    xh = x0 + n*sx*hx; yh = y0 - sy*hy/2;
    plot(xh(1), yh(1), 'o', 'color','b', 'MarkerFaceColor','b');
    quiver(xh, yh, mu, eta, 0.4, 'color','b', 'MaxHeadSize',0.8);
end

% Grade ---------------------------------------------------------------
cx = hx/2 + hx*(0:N-1); cy = hy/2 + hy*(0:N-1);
[x,y] = meshgrid(cx, cy); plot(x,y,'ko');
cx = 0 + hx*(0:N); cy = hy/2 + hy*(0:N-1);
[x,y] = meshgrid(cx, cy); plot(x,y,'ko');
cx = hx/2 + hx*(0:N-1); cy = 0 + hy*(0:N);
[x,y] = meshgrid(cx, cy); plot(x,y,'ko');
% Varredura da grade --------------------------------------------------
for j = 0 : N-1 % para cada coluna
    for i = 0 : N-1 % para cada linha
        if (i+j > f); continue; end
        if i+j==f, c='r'; else; c='b'; end
        cx = (xbeg + sx*hx*j)*[1 1 1];
        cy = (ybeg + sy*hy*i)*[1 1 1];

        % plota a origem e direções de psiC ---------------------------
        plot(cx(1), cy(1), 'o', 'color',c, 'MarkerFaceColor',c);
        quiver(cx, cy, mu, eta, 0.4, 'color',c, 'MaxHeadSize',0.8);

        % plota a origem e direções de psiVout ------------------------
        plot(cx(1)+sx*hx/2, cy(1), 'o', 'color',c, 'MarkerFaceColor',c);
        quiver(cx+sx*hx/2, cy, mu, eta, 0.4, 'color',c, 'MaxHeadSize',0.8);

        % plota a origem e direções de psiHout ------------------------
        plot(cx(1), cy(1)+sy*hy/2, 'o', 'color',c, 'MarkerFaceColor',c);
        quiver(cx, cy+sy*hy/2, mu, eta, 0.4, 'color',c, 'MaxHeadSize',0.8);
    end
end
end
if exist('dirPath', 'var')
    name = sprintf('%s/SweepFinal%d', dirPath, q+1);
    saveas3(fig, name, 'pdf', 12, 12);
end
end

end