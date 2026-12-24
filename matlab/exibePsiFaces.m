% Plota os fluxos angulares
clear; clc;

%TODO ler o JSON em C:\devhg\mcct\Glioma\KEFSNXYP5_Visual Studio\KEFSNXYP5++\saida\Cenario10\resultado.txt

pathR = '..\saida\Cenario0\resultado.txt';
%path = '..\saida\Cenario6\psiC.txt';
pathV = '..\saida\Cenario0\psiV.txt';
pathH = '..\saida\Cenario0\psiH.txt';

%data = dlmread(path);
dataV = dlmread(pathV);
dataH = dlmread(pathH);
Nx = 60; %TODO pegar do JSON
Ny = 60; %TODO pegar do JSON
Ng = 30; %TODO pegar do JSON
Nd = 40; %TODO pegar do JSON
No = Nd/4;
g = 28;
% Malhas Central
[X,Y] = meshgrid(0 : Nx-1, 0 : Ny-1);
vx = X.*0; vy = Y.*0;
% Malha Vertical
[Xv,Yv] = meshgrid(-0.5 : Nx, 0 : Ny-1);
vxV = Xv.*0; vyV = Yv.*0;
% Malha Horizontal
[Xh,Yh] = meshgrid(0 : Nx-1, -0.5 : Ny);
vxH = Xh.*0; vyH = Yh.*0;


%alocar as Nd direções
deltaTheta = 2*pi / Nd;
theta0 = deltaTheta / 2;
t = 0:Nd-1;
thetas = theta0 + t*deltaTheta;

mus = cos(thetas);
etas = sin(thetas); 
sinalX = [1,-1,-1,1];
sinalY = [1,1,-1,-1];

%blocos = data(1+(g-1)*Ny*Nd : g*Ny*Nd, :);
blocosV = dataV(1+(g-1)*(Ny+1)*Nd : g*(Ny+1)*Nd, :);
blocosH = dataH(1+(g-1)*(Ny+1)*Nd : g*(Ny+1)*Nd, :);

h = figure(1); 
clf(1);
view(2); grid on; axis equal; axis([-1, Nx+1, -1, Ny+1]);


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
    quiver(Xv, Yv, vxV, vyV, 0.22, 'color', [1.0,0.0,0.0], 'ShowArrowHead', 'off');    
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
    quiver(Xh, Yh, vxH, vyH, 0.22, 'color', [0.0,0.0,1.0], 'ShowArrowHead', 'off');      
end

% Colocar um CheckDD para saber se:
%   1) psiC = 0.5(psiV_esq + psiV_dir)
%   2) psiC = 0.5(psiH_inf + psiH_sup)

hold off
fprintf('Fim\n');
