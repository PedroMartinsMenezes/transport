clear; clc;

% MatLab ==================================================================
fprintf('Lendo a dose ...\n');
tic;
filename = '../Saida/Cenario10/Dose.txt';
u = dlmread(filename, ';');
[rows, cols] = size(u);
cols = rows / 30;
u = u(:, 1:cols);
vmax = max(max(u));

g = 30;
row1 = 1 + (g-1)*cols;
row2 = row1 + cols - 1;
u = u(row1 : row2, :);

u(u > 0) = vmax/4;
u(u <= 0)= 0;

fprintf('Gerando as imagens ...\n');
tic;
h = figure(2);
set(h,'WindowStyle','docked');

%set(gcf, 'visible','off');
surf( u, 'EdgeColor','none');  
view(2); axis equal tight; caxis([0 vmax]);
title('Dose');
colormap(gcf, jet); 
%shading interp;
shading flat;
colorbar; 
xlabel('x'); 
ylabel('y'); 
box on; 
%saveas2(h, '../Saida/Material.png'); %Arquivo PNG



toc;

fprintf('Fim. Tempo(s): %f\n', toc);
