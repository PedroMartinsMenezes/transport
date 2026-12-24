% Plota os fluxos angulares
clear; clc;

path = '..\saida\Cenario10\psiC.txt';
pathV = '..\saida\Cenario10\psiV.txt';
pathH = '..\saida\Cenario10\psiH.txt';
resultado = jsondecode(fileread('..\saida\Cenario10\Resultado.txt'));

data = dlmread(path);       data(data<0) = 0;
dataV = dlmread(pathV);     dataV(dataV<0) = 0;
dataH = dlmread(pathH);     dataH(dataH<0) = 0;

Nx = resultado.Grade(1);
Ny = resultado.Grade(2);
Ng = resultado.Grupos;
Nd = resultado.Direcoes;

t = (0:Nd-1) * (2*pi/Nd);     % ângulos entre 0 e 2pi dos M vetores 
c = cos(t); s = sin(t);     % componentes x,y dos vetores

No = Nd/4;
g = 1;
% Malhas Central
[X,Y] = meshgrid(0 : Nx-1, 0 : Ny-1);
vx = X.*0; vy = Y.*0;
% Malha Vertical
[Xv,Yv] = meshgrid(0-0.5 : Nx-0.5, 0 : Ny-1);
vxV = Xv.*0; vyV = Yv.*0;
% Malha Horizontal
[Xh,Yh] = meshgrid(0 : Nx-1, 0-0.5 : Ny-0.5);
vxH = Xh.*0; vyH = Yh.*0;

mus = c;
etas = s;
sinalX = [1,-1,-1,1];
sinalY = [1,1,-1,-1];

blocos = data(1+(g-1)*Ny*Nd : g*Ny*Nd, :);
blocosV = dataV(1+(g-1)*(Ny+1)*Nd : g*(Ny+1)*Nd, :);
blocosH = dataH(1+(g-1)*(Ny+1)*Nd : g*(Ny+1)*Nd, :);

h = figure(2);
set(h,'WindowStyle','docked');
clf(2);
view(2); grid on; axis equal; axis([-1, Nx+1, -1, Ny+1]);
%rectangle('Position', [15, 15, 15, 15], 'EdgeColor','r');

%Fluxos centrais
for i = 0 : Nd-1
    m = 1 + mod(i,No);    
    q = 1 + floor(mod(i,Nd)/No);
    sx = sinalX(q);
    sy = sinalY(q);
    mu = mus(m);
    eta = etas(m);
    
    vx = blocos(1+i*Nx:(i+1)*Nx, :)*sx*mu;
    vy = blocos(1+i*Ny:(i+1)*Ny, :)*sy*eta;
    hold on  
    
    quiver(X, Y, vx, vy, 0.22, 'color', [0.0,0.0,0.0]);    
end

% Fluxos Verticais
for i = 0 : Nd-1
    m = 1 + mod(i,No);    
    q = 1 + floor(mod(i,Nd)/No);
    sx = sinalX(q);
    sy = sinalY(q);
    mu = mus(m);
    eta = etas(m);    
    vxV = blocosV(1+i*Ny:(i+1)*Ny, :)*sx*mu;
    vyV = blocosV(1+i*Ny:(i+1)*Ny, :)*sy*eta;
    hold on  
    quiver(Xv, Yv, vxV, vyV, 0.22, 'color', [1.0,0.0,0.0]);    
end

% Fluxos Horizontais
for i = 0 : Nd-1
    m = 1 + mod(i,No);    
    q = 1 + floor(mod(i,Nd)/No);
    sx = sinalX(q);
    sy = sinalY(q);
    mu = mus(m);
    eta = etas(m);
    ny = Ny + 1;
    vxH = blocosH(1+i*ny:(i+1)*ny, :)*sx*mu;
    vyH = blocosH(1+i*ny:(i+1)*ny, :)*sy*eta;
    hold on  
    quiver(Xh, Yh, vxH, vyH, 0.22, 'color', [0.0,0.0,1.0]);    
end

% Colocar um CheckDD para saber se:
%   1) psiC = 0.5(psiV_esq + psiV_dir)
%   2) psiC = 0.5(psiH_inf + psiH_sup)

hold off
%saveas(h, 'Psi', 'png');
%saveas(h, 'Psi', 'fig');
fprintf('Fim\n');
