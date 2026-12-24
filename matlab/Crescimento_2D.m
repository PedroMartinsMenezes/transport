clear; clc;
%Parâmetros ---------------------------------------------------------------
L  = 3;                         %Dimensão espacial
S  = 30;                        %Discretização espacial
nx = S;                         %Number of steps in space(x)
ny = S;                         %Number of steps in space(y)       
nt = 500;                       %Number of time steps 
dt = 0.005;                     %Width of each time step
sx = L;                         %Width of space(x)
sy = L;                         %Width of space(y)
dx = sx/(nx-1);                 %Width of space step(x)
dy = sy/(ny-1);                 %Width of space step(y)
dL = L/(S-1);                   %Width of space step(x and y)
x  = 0:dx:sx;                   %Range of x in grid points
y  = 0:dy:sy;                   %Range of y in grid points
u  = zeros(nx,ny);              %Solution u
%Coeficientes -------------------------------------------------------------
D  = 0.05;                      %Coeficiente de difusão 0.0039 mm^2/dia
P  = 0.8;                     %Coeficiente de proliferação 0.0453/dia
R  = -1.2;                    %Coeficiente de reação 
alpha = 0.0305;

beta = (1/10)*alpha;
nome = 'proliferacao_pura';
%Condições de contorno (Dirichlet) Não usado ------------------------------
UW=0; UE=0; US=0; UN=0;         %x=0, x=L, y=0, y=L
%Condições de contorno (Neumann)
UnW=0; UnE=0; UnS=0; UnN=0;     %du/dn=UnW, du/dn=UnE, du/dn=UnS, du/dn=UnN
%%Descrição do modelo -----------------------------------------------------
fprintf('Dimensões     : sx(%d) sy(%d) t(%.2f)\n', sx, sy, nt*dt);
fprintf('Resoluções    : nx(%d) ny(%d) nt(%d)\n', nx, ny, nt);
fprintf('Discretizações: dx(%f) dy(%f) dt(%f)\n', dx, dy, dt);
fprintf('Iterações     : %d\n', nt);
fprintf('Coeficientes  : D(%f) P(%f) R(%f)\n', D, P, R);
if (D ~=0 && P == 0 && R == 0); fprintf('Difusão pura\n'); end
if (P ~=0 && D == 0 && R == 0); fprintf('Proliferação pura\n'); end
%Solução inicial ----------------------------------------------------------
i = 1+(1/3)*nx : (2/3)*nx;
j = 1+(1/3)*ny : (2/3)*ny;
u(i,j) = 2;

%Criação da figura --------------------------------------------------------
fig = figure(1);
h = surf(x, y, u, 'EdgeColor','none');
set(h,'ZDataSource','u');
%axis equal;
title({['Crescimento 2D, Time(s) = ',num2str(0)]});
shading interp; xlabel('X'); ylabel('Y'); zlabel('Z - População');
colorbar; caxis([0, 2]); axis ([0 3 0 3 0 2]); view(0, 0*90);

%saveas2(fig, '0');
   
% Loop principal ----------------------------------------------------------
fprintf('População Ini : min(%f) max(%f) total(%f)\n', min(min(u)), max(max(u)), sum(sum(u)));
i = 2:nx-1; j = 2:ny-1;
for it = 0:nt
    title({['Crescimento 2D, Time(s) = ',num2str(it*dt)]});

    %RHS: cálculos dos termos da EDP
    diffusion = D*(u(i+1,j)+u(i-1,j)+u(i,j-1)+u(i,j+1)-4*u(i,j))/(dL*dL);
    proliferation = P*u(i,j);
    reaction = R*u(i,j);
    
    %if (it == 100); saveas2(fig, '1'); end
    %if (it == 200); saveas2(fig, '2'); end
    %if (it == 300); saveas2(fig, '3'); end
    %if (it == 400); saveas2(fig, '4'); end
    %if (it == 500); saveas2(fig, '5'); end
    
    %LHS: cálculo do termo transiente
    u(i,j) = u(i,j) + dt*(diffusion + proliferation + reaction);
    
    %Boundary Condition Neumann: Sem cresimento para fora do domínio
    u( 1,:) = (4*u(2   ,:) - u(3   ,:))/3;
    u(nx,:) = (4*u(nx-1,:) - u(nx-2,:))/3;
    u(:, 1) = (4*u(:,   2) - u(:   ,2))/3;
    u(:,ny) = (4*u(:,ny-1) - u(:,ny-2))/3;
    
    %Atualiza a exibição da solução
    drawnow; refreshdata(h)
end
% Finalização -------------------------------------------------------------
fprintf('População Fim : min(%f) max(%f) total(%f)\n', min(min(u)), max(max(u)), sum(sum(u)));
fprintf('Fim. Iterações(%d)\n', nt);
save(nome, 'u');




