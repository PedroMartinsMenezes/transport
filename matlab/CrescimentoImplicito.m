% Formulação Implícita
%
% TODO: Usar o exemplo de matriz penta diagonal e resolver o crescimento
% pelo método implícito de Euler

clc; clear; tstart = tic; tic;
disp('Helmholtz_2D_Centrada');
% -------------------------------------------------------------------------
% Parametros de Entrada
% -------------------------------------------------------------------------
teta = [pi/16; pi/8; 3*pi/16];      % Angulos para direcao de ondas
k = 10;                             % Numero de onda
n = 200;
N = n+2;                            % Numero de pontos em x e y
L = 1;                              % Largura e Altura do domínio
Ax = 0;                             % Dominio em Ox = [Ax,Bx]
Bx = L;
Ay = 0;                             % Dominio em Oy = [Ay,By]
By = L;
h = L/(N - 1);                      % Distancia entre nos em x e y
fprintf('[%8.3f %8.3f] Simulação: (h=%.4f, k=%d, resolução=%dx%d)\n', toc(tstart), toc, h, k, N, N); tic;
% Malha -------------------------------------------------------------------
npt = N*N;                          % Numero total de pontos
Nix = N-2;                          % Numero de pontos internos em x
Niy = N-2;                          % Numero de pontos internos em y
Ni = Niy*Nix;                       % Numero de pontos internos na malha
[X,Y] = meshgrid(Ax:h:Bx, Ay:h:By); % Malha das solucoes
fprintf('[%8.3f %8.3f] call: meshgrid\n', toc(tstart), toc); tic;

% Inicializacoes
A = spalloc(Ni, Ni, 5*Ni); % Inicializacao da Matriz de Rigidez
fprintf('[%8.3f %8.3f] call: spalloc\n', toc(tstart), toc); tic;
b = zeros(Ni, 1); % Inicializacao do vetor b
exact = zeros(N, N); % Inicializacao da solucao exata
aprox = zeros(N, N); % Inicializacao da solucao aproximada
fprintf('[%8.3f %8.3f] alloc: b, exact, aprox\n', toc(tstart), toc); tic;

% -------------------------------------------------------------------------
% Definindo os coeficientes da Matriz Pentadiagonal
% -------------------------------------------------------------------------
% Coeficientes da matriz penta diagonal
Dp  = ((h^2)*(k^2)-4);                  % Diagonal Principal
Ds  = 1;                                % Diagonal Superior
Di  = 1;                                % Diagonal Inferior
Dsa = 1;                                % Diagonal Superior Afastada
Dia = 1;                                % Diagonal Inferior Afastada

diags = zeros(Ni, 5);
diags(1:Ni - n   , 1) = Dia;
diags(:          , 2) = Di; 
diags(n*(1:n)    , 2) = 0;
diags(:          , 3) = Dp;
diags(:          , 4) = Ds; 
diags(1+n*(0:n-1), 4) = 0;
diags((n+1):Ni   , 5) = Dsa;
A = spdiags(diags, [-n -1 0 1 n], Ni, Ni);
fprintf('[%8.3f %8.3f] fill: A\n', toc(tstart), toc); tic;

% -------------------------------------------------------------------------
% Solução analítica
% -------------------------------------------------------------------------
bc = @(x,y)  (cos(k*(x.*cos(teta(1))+y.*sin(teta(1))))) + ...
             (cos(k*(x.*cos(teta(2))+y.*sin(teta(2))))) + ...
             (cos(k*(x.*cos(teta(3))+y.*sin(teta(3)))));

% -------------------------------------------------------------------------
% Atribuicao das condicoes de Contorno ao termo fonte
% -------------------------------------------------------------------------
b(:) = 0;                               % Inicializamos o termo fonte

t = (0 : n-1)';
indEsq     = 1           + t*n;         % Contorno Lateral Esquerdo
indDir     = n           + t*n;         % Contorno Lateral Direito
indInf     = 1           + t;           % Contorno Inferior
indSup     = (n-1)*n + 1 + t;           % Contorno Superior

tx = Ax+(1+t)*h;
ty = Ay+(1+t)*h;
b(indEsq) = b(indEsq) - bc(Ax, ty);     % i(t) = 1 + t*n
b(indDir) = b(indDir) - bc(Bx, ty);     % i(t) = n + t*n
b(indInf) = b(indInf) - bc(tx, Ay);     % i(t) = 1 + t
b(indSup) = b(indSup) - bc(tx, By);     % i(t) = (n-1)*n+1 + t
% -------------------------------------------------------------------------
fprintf('[%8.3f %8.3f] fill: b\n', toc(tstart), toc); tic;

% Resolucao do Sistema Linear
u = A\b;
fprintf('[%8.3f %8.3f] calc: A\\b \n', toc(tstart), toc); tic;

% -------------------------------------------------------------------------
% Solucao Analítica
% -------------------------------------------------------------------------
for p = 1 : length(teta)
    exact = exact + cos(k*(X.*cos(teta(p))+Y.*sin(teta(p))));
end
fprintf('[%8.3f %8.3f] fill: exact\n', toc(tstart), toc); tic;

% -------------------------------------------------------------------------
% Solucao Aproximada
% -------------------------------------------------------------------------
aprox = exact; % Valores do contorno
% Valores do interior
for lin=1:Nix
    for col=1:Niy
        aprox(lin+1,col+1) = u((lin-1)*Niy+col);
    end
end
fprintf('[%8.3f %8.3f] fill: aprox\n', toc(tstart), toc); tic;

% -------------------------------------------------------------------------
% Exibição das saídas
% -------------------------------------------------------------------------
% intervalos mínimo e máximo da solução aproximada
zmin = round(min(min(aprox))-0.1,1);
zmax = round(max(max(aprox))+0.1,1);
fprintf('[%8.3f %8.3f] calc: zmin, zmax\n', toc(tstart), toc); tic;
% -------------------------------------------------------------------------
% Solução Analitica: Perspectiva e Topo
tit = sprintf('Solução Analítica (h=%.4f, k=%d)', h, k);
exibeSaida(1, tit, X, Y, exact, 'X', 'Y', 'u', zmin,zmax, -45, 30);
fprintf('[%8.3f %8.3f] show: exact\n', toc(tstart), toc); tic;
% saveas2(gcf, sprintf('analiticaCentrada%d', 1));
% exibeSaida(2, tit, X, Y, exact, 'X', 'Y', 'u', zmin,zmax, 0, 90);
% saveas2(gcf, sprintf('analiticaCentrada%d', 2));
% -------------------------------------------------------------------------
% Solução Aproximada: Perspectiva e Topo
tit = sprintf('Solução Dif. Centrada (h=%.4f, k=%d)', h, k);
exibeSaida(3, tit, X, Y, aprox, 'X', 'Y', 'u', zmin,zmax, -45, 30);
fprintf('[%8.3f %8.3f] show: aprox\n', toc(tstart), toc); tic;
% saveas2(gcf, sprintf('centrada%d', 1));
% exibeSaida(4, tit, X, Y, aprox, 'X', 'Y', 'u', zmin,zmax, 0, 90);
% saveas2(gcf, sprintf('centrada%d', 2));

% figura = 1;
% figure(figura);
% titulo = sprintf('Solução Analítica (h=%.4f)', h);
% set(gcf,'name',titulo);
% surf(X,Y,exact, 'EdgeAlpha',0.1);
% xlabel('X'); ylabel('Y'); zlabel('u'); title(titulo);
% axis([0,1,0,1,zmin,zmax]);
% view(-45, 30); saveas2(gcf, sprintf('analitica%d', figura+0));
% % -------------------------------------------------------------------------
% figura = 10;
% figure(figura);
% titulo = sprintf('Solução Dif. Centrada (h=%.4f)', h);
% set(gcf,'name',titulo);
% surf(X,Y,aprox, 'EdgeAlpha',0.1);
% xlabel('X'); ylabel('Y'); zlabel('u'); title(titulo);
% axis([0,1,0,1,zmin,zmax]);
% view(-45, 30);  saveas2(gcf, sprintf('centrada%d', figura+0));
% -------------------------------------------------------------------------
% figura = 100;
% figure(figura);
% titulo = sprintf('Soluções Analítica e Centrada (h=%.4f)', h);
% set(gcf,'name',titulo);
% surf(X,Y,exact, 'EdgeAlpha',0.1);
% xlabel('X'); ylabel('Y'); zlabel('u'); title(titulo);
% axis([0,1,0,1,zmin,zmax]);
% hold on;
% %mesh(X,Y,aprox,'edgecolor','k');
% plot3(X,Y,aprox,'Color','[0 0 0]');
% view(-45, 30);
% -------------------------------------------------------------------------


% x = Ax:h:Bx;
% locations = {'best','best','best','best','best'};
% figura = 20;
% for i = 2 : 2
%     figure(figura+i);
%     titulo = sprintf('Dif. Centrada em Y=%0.2f (h=%.4f, k=%d)', i/4, h, k);
%     set(gcf,'name',titulo);
%     
%     linha = round(i * N/4);
%     linha = min(max(linha, 1), N);
% 	A1 = exact(linha, :);
%     A2 = aprox(linha, :);
%     plot(x, A1, '-', x, A2, 's');
%     axis([0,1,zmin,zmax]);
%     xlabel('X'); ylabel('u'); title(titulo);
%     legend('Sol.Analítica','Sol.Dif.Centrada', 'Location',locations{i+1}); legend('boxoff');
%               
%     saveas2(gcf, sprintf('perfilCentradaY%d', figura+i));
% end

% Soluções nos planos paralelos ao plano x=0.5
% y = Ay:h:By;
% locations = {'best','best','best','best','best'};
% figura = 30;
% for i = 2 : 2
%     figure(figura+i);    
%     titulo = sprintf('Dif. Centrada em X=%0.2f (h=%.4f, k=%d)', i/4, h, k);
%     set(gcf,'name',titulo);
%     
%     coluna = round(i * N/4);
%     coluna = min(max(coluna, 1), N);
% 	A1 = exact(:, coluna);
%     A2 = aprox(:, coluna);
%     plot(x, A1, '-', x, A2, 's');
%     axis([0,1,zmin,zmax]);
%     xlabel('Y'); ylabel('u'); title(titulo);
%     legend('Sol.Analítica','Sol.Dif.Centrada', 'Location',locations{i+1}); legend('boxoff');
%     saveas2(gcf, sprintf('perfilCentradaX%d', figura+i));    
% end

% -------------------------------------------------------------------------
%Fim
%fprintf('Exact: min(%.4f) max(%.4f)\n', min(min(exact)), max(max(exact)));
%fprintf('Aprox: min(%.4f) max(%.4f)\n', min(min(aprox)), max(max(aprox)));

% -------------------------------------------------------------------------
% Erro relativo
% -------------------------------------------------------------------------
erroRelativo = norm(exact - aprox)/norm(exact);
fprintf('[%8.3f %8.3f] Erro relativo: %.4f\n', toc(tstart), toc, erroRelativo); tic;

% -------------------------------------------------------------------------
fprintf('[%8.3f %8.3f] Fim\n', toc(tstart), toc);




