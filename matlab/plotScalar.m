% Exibe o fluxo escalar
function plotScalar(dirPath)

L = 6;      %Largura total
w = L;      %Largura
h = L;      %Altura
N = 3;      %Resolução NxN da grade
hx = w/N;   %Intervalo X
hy = h/N;   %Intervalo Y
NF = 2*N;   %Número de frentes de varredura

% Figura ------------------------------------------------------------------
fig = figure(100); clf(100); set(fig,'WindowStyle','docked'); box off;
view(2); axis equal; set(gca,'XColor', 'none','YColor','none')
% define a área de visualização -------------------------------------------
dx = 0.3*hx; dy = 0.3*hy;
xmin=-dx; xmax=w+dx; ymin=-dy; ymax=h+dy;
axis([xmin, xmax, ymin, ymax]);
% -------------------------------------------------------------------------
hold on;
% Grade -------------------------------------------------------------------
[x,y] = meshgrid(0:hx:w, 0:hy:h); 
plot(x,y,'k'); 
plot(y,x,'k');
% Fluxo -------------------------------------------------------------------
cx = hx/2 + hx*(0:N-1); cy = hy/2 + hy*(0:N-1);
[x,y] = meshgrid(cx, cy); plot(x,y,'o', 'color','b', 'MarkerFaceColor','b');

% Salva a figura em arquivo -----------------------------------------------
if exist('dirPath', 'var')
    name = sprintf('%s/Scalar', dirPath);
    saveas3(fig, name, 'pdf', 12, 12);
end

end