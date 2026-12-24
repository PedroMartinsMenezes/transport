% Plota os fluxos escalares
clear; clc;

path = '..\saida\Cenario1\phi.txt';
jsonPath = '..\saida\Cenario1\Resultado.txt';

resultado = jsondecode(fileread(jsonPath));

u = dlmread(path);

Nx = resultado.Grade(1);
Ny = resultado.Grade(2);
G = resultado.Grupos;
D = resultado.Direcoes;
gIni = 28;
gFim = 28;
vmin = resultado.FluxoMin;
vmax = resultado.FluxoMax;

for g = gIni : gFim
    i = g - 1;    
    h = figure(100+g);
    set(h,'WindowStyle','docked');
    clf(100+g);
    linhaIni = 1+i*Ny;
    linhaFim = (i+1)*Ny;
    matriz = u(linhaIni : linhaFim, :);
    surf( matriz, 'EdgeColor','none'); 
    view(2); grid on; axis equal; axis([0, Nx+1, 0, Ny+1]);
    caxis([vmin vmax])
    colormap(gcf, jet);
    colorbar;
    xlabel('x (cm)'); 
	ylabel('y (cm)'); 
    shading flat;
    %shading interp;
end
%saveas(h, 'Phi', 'png');
fprintf('Fim\n');
