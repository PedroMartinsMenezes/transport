clear;

% MatLab ==================================================================
fprintf('Lendo as doses totais ...\n');
tic;

cenarios = [2, 3, 7, 5, 4];

for cenario = cenarios
    %carregamos as 30 matrizes de doses (uma para cada grupo)
    filename = sprintf("../Saida/Cenario%d/Dose.txt", cenario);
    doses = dlmread(filename, ';');
    
    %doses = doses * 1E-6;    
    %dlmwrite(filename, doses, 'delimiter',';');
    
    [rows, cols] = size(doses);
    cols = rows / 30;
    %selecionamos a matriz do grupo 28
    grupo = 28;
    linhaIni = 1+(grupo-1)*cols;
    linhaFim = grupo*cols;    
    doseGrupo28 = doses(linhaIni:linhaFim, 1:cols);
    %calculamos a dose total
    doseTotal = sum(sum(doseGrupo28));
    %imprimimos o valor
    fprintf("Dose do cenário %d: %.6f\n", cenario, doseTotal);
end

fprintf("Fim\n");
