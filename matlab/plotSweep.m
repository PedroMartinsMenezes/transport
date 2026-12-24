% Exibe a varredura no quadrante q=0/1/2/3. Salva a figura em arquivo.
function plotSweep(q, dirPath)

L = 6;      %Largura total
w = L;      %Largura
h = L;      %Altura
N = 3;      %Resolução NxN da grade
hx = w/N;   %Intervalo X
hy = h/N;   %Intervalo Y
NF = 2*N;   %Número de frentes de varredura

%define as frentes de varredura em X e Y ----------------------------------
if (q == 0 || q == 3), fx=0; else; fx=1; end
if (q == 0 || q == 1), fy=0; else; fy=1; end
%define as posições iniciais e finais de varredura ------------------------
sx = (-1)^fx; xbeg = fx*L + sx*hx/2;
sy = (-1)^fy; ybeg = fy*L + sy*hy/2;
%define as cores do contorno ----------------------------------------------
if fx==0, cL='b'; cR='r'; else; cL='r'; cR='b'; end
if fy==0, cB='b'; cT='r'; else; cB='r'; cT='b'; end

% Para cada frente de verredura, uma figura diferente ---------------------
for f = 0 : NF-1
    % Figura --------------------------------------------------------------
    fig = figure((q+1)*10+f); clf((q+1)*10+f); set(fig,'WindowStyle','docked'); box off;
    view(2); axis equal; set(gca,'XColor', 'none','YColor','none')
    % define a área de visualização -------------------------------------------
    dx = 0.3*hx; dy = 0.3*hy;
    xmin=-dx; xmax=w+dx; ymin=-dy; ymax=h+dy;
    axis([xmin, xmax, ymin, ymax]);
    % ---------------------------------------------------------------------
    hold on;
    % Grade ---------------------------------------------------------------
    [x,y] = meshgrid(0:hx:w, 0:hy:h); 
    plot(x,y,'k'); 
    plot(y,x,'k');
    % Contorno ------------------------------------------------------------
    plot([0,0],[0,h],'LineWidth',2,'Color',cL); %Left
    plot([w,w],[0,h],'LineWidth',2,'Color',cR); %Right
    plot([0,w],[0,0],'LineWidth',2,'Color',cB); %Bottom
    plot([0,w],[h,h],'LineWidth',2,'Color',cT); %Top
    % Fonte fixa ----------------------------------------------------------
    cxV = fx*w + zeros(1,N); cyV = hy/2 + hy*(0:N-1); mu = cxV; eta = cyV;
    cyH = fy*h + zeros(1,N); cxH = hy/2 + hy*(0:N-1);
    for a = [15,45,75]
        mu(:) = sx*cosd(a); eta(:) = sy*sind(a);
        quiver(cxV, cyV, mu, eta, 0.3, 'color','b', 'MaxHeadSize', 0.1);
        quiver(cxH, cyH, mu, eta, 0.3, 'color','b', 'MaxHeadSize', 0.1);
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
            % plota o psiC (ponto) ----------------------------------------
            cx = xbeg + sx*hx*j; cy = ybeg + sy*hy*i;
            plot(cx, cy, 'o', 'color',c, 'MarkerFaceColor',c);
            % plota o psiC (direções) -------------------------------------
            for a = [15,45,75]
                mu = sx*cosd(a); eta = sy*sind(a);
                quiver(cx, cy, mu, eta, 0.6, 'color',c, 'MaxHeadSize',0.8);
            end
            % plota o psiVout (ponto) -------------------------------------
            cx = xbeg + sx*hx/2 + sx*hx*j; cy = ybeg + sy*hy*i;
            plot(cx, cy, 'o', 'color',c, 'MarkerFaceColor',c);
            % plota o psiVout (direções) ----------------------------------
            for a = [15,45,75]
                mu = sx*cosd(a); eta = sy*sind(a);
                quiver(cx, cy, mu, eta, 0.6, 'color',c, 'MaxHeadSize',0.8);
            end
            % plota o psiHout (ponto) -------------------------------------            
            cx = xbeg + sx*hx*j; cy = ybeg + sy*hy/2 + sy*hy*i;
            plot(cx, cy, 'o', 'color',c, 'MarkerFaceColor',c);
            % plota o psiHout (direções) ----------------------------------
            for a = [15,45,75]
                mu = sx*cosd(a); eta = sy*sind(a);
                quiver(cx, cy, mu, eta, 0.6, 'color',c, 'MaxHeadSize',0.8);
            end
        end
    end
    if exist('dirPath', 'var')
        name = sprintf('%s/SweepQ%dF%d', dirPath, q+1, f+1);
        saveas3(fig, name, 'pdf', 12, 12);
    end
end
end