clear; clc; close all;

% Tecido 1
for m = [0,1,2,3]
    path = sprintf("..\\entrada\\dados_homogeneos\\Bloco_P%d\\Tecido1.XS%d.dat", m, m);
    ords = dlmread(path);
    for pag = 1:3
        col1 = 1+(pag-1)*10;
        col2 = pag*10;
        tab = ords(:, col1:col2);
        salvaTabela(sprintf("Tecido1.XS%d.%d.txt", m, pag), tab, m, pag);
    end
end

% Tecido 2
for m = [0,1,2,3]
    path = sprintf("..\\entrada\\Secoes_BCHNO\\Sigma_S%d\\Tecido2.XS%d.120ppm.dat", m, m);
    ords = dlmread(path);
    for pag = 1:3
        col1 = 1+(pag-1)*10;
        col2 = pag*10;
        tab = ords(:, col1:col2);
        salvaTabela(sprintf("Tecido2.XS%d.%d.txt", m, pag), tab, col1, pag);
    end
end

disp("Fim");