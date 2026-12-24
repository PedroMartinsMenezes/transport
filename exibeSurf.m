clear; clc; close all;

%openfig('fluxos/Fluxo-01.fig');
%openfig('fluxos/surf_Fluxo-01.fig');

% MatLab ==================================================================
fprintf('Lendo os fluxos ...\n');
tic;
filedir = dir('saida/phi*.txt');
filename = sprintf('saida/%s', filedir.name);
%u = dlmread('saida/phi.S4_P3_X30_Y30.txt');
u = dlmread(filename);

%padroniza o arquivo de saída para usar separador tabular
outputFilename = sprintf('saida/out.%s', filedir.name);

dlmwrite(outputFilename, u, 'delimiter','\t', 'precision',10)
fprintf('Concluído: Tempo(s): %f\n', toc);

[rows, cols] = size(u);
numGrupos = rows / cols;

%obtendo os valores mínimos e máximos para fixar a escala do colorbar
umin = min(min(u));
umax = max(max(u));

%valores do colorbar
cmin = umin;
cmax = umax;

fprintf('Valor mínimo: %f\n', umin);
fprintf('Valor máximo: %f\n', umax);

fileID = fopen('resultado.txt','a');
fprintf(fileID, 'Campo Escalar:\n');
fprintf(fileID, 'Linhas: %f\n', rows);
fprintf(fileID, 'Resolução: %f x %f\n', cols, cols);
fprintf(fileID, 'Grupos: %f\n', numGrupos);
fprintf(fileID, 'Valor Mínimo: %.10f\n', umin);
fprintf(fileID, 'Valor Máximo: %.10f\n', umax);
fclose(fileID);


fprintf('Gerando as imagens ...\n');
tic;
h = figure('Name', 'Fluxos');
for i = 1 : numGrupos
    name = sprintf('Fluxo-%02d', i);
    
    %set(gcf, 'visible','off');
    surf( u( 1+(i-1)*cols:i*cols, 1:cols), 'EdgeColor','none');  
    view(2); axis equal tight;  caxis([cmin cmax]);
    title(name);
    colormap(gcf, jet); 
	%shading interp;
	shading flat;
	colorbar; 
	xlabel('x'); 
	ylabel('y'); 
	box on; 
    saveas2(h, sprintf('fluxos/%s',name)); %Arquivo PNG
	%saveas(h, sprintf('fluxos/%s',name)); %Arquivo FIG
end
toc;

fprintf('Fim. Tempo(s): %f\n', toc);