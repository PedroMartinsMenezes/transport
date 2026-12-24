clear; clc;

% MatLab ==================================================================
fprintf('Lendo o material ...\n');
tic;
filename = '../Saida/Cenario10/Material.txt';
u = dlmread(filename);

[rows, cols] = size(u);
cols = rows;
u = u(:, 1:cols);

fprintf('Gerando as imagens ...\n');
tic;
h = figure(1);
set(h,'WindowStyle','docked');

%set(gcf, 'visible','off');
surf( u, 'EdgeColor','none');  
view(2); axis equal tight; caxis([0 2]);
title('Material');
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
