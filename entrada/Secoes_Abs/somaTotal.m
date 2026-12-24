% =========================================================================
% Seção de Choque de Absorção
% Material: Equivalente (com Boro)
% =========================================================================
clear; clc; close all;
b = dlmread('Boro_SigmaA_micro.dat');

%densidades do Boro
B10ppm  = 5.57E-1 * b; %Valor da tabela 4.2: 5.57E-7 x 10^24
B30ppm  = 3 * B10ppm;
B60ppm  = 6 * B10ppm;
B90ppm  = 9 * B10ppm;
B120ppm  = 12 * B10ppm;

%seção de choque de material com boro 10ppm
SigmaT10 = B10ppm;
fprintf('MinMax 10ppm: (%f, %f)\n', min(B10ppm), max(B10ppm));
dlmwrite('Boro.SigmaA.10ppm.dat', SigmaT10, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 30ppm
SigmaT30 = B30ppm;
fprintf('MinMax 30ppm: (%f, %f)\n', min(B30ppm), max(B30ppm));
dlmwrite('Boro.SigmaA.30ppm.dat', SigmaT30, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 60ppm
SigmaT60 = B60ppm;
fprintf('MinMax 60ppm: (%f, %f)\n', min(B60ppm), max(B60ppm));
dlmwrite('Boro.SigmaA.60ppm.dat', SigmaT60, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 90ppm
SigmaT90 = B90ppm;
fprintf('MinMax 90ppm: (%f, %f)\n', min(B90ppm), max(B90ppm));
dlmwrite('Boro.SigmaA.90ppm.dat', SigmaT90, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 120ppm
SigmaT120 = B120ppm;
fprintf('MinMax 120ppm: (%f, %f)\n', min(B120ppm), max(B120ppm));
dlmwrite('Boro.SigmaA.120ppm.dat', SigmaT120, 'delimiter','\t', 'precision',10);

