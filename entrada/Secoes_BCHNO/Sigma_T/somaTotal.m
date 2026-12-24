% =========================================================================
% Seção de Choque Total
% Material: Equivalente (com Boro)
% =========================================================================
clear; clc; close all;

C = dlmread('macrototalcarb.dat');
H = dlmread('macrototalhidrog.dat');
N = dlmread('macrototalnitrog.dat');
O = dlmread('macrototaloxig.dat');
b = dlmread('micro_total_boro10.txt');

%densidades do Boro
B10ppm  = 5.57E-1 * b; %Valor da tabela 4.2: 5.57E-7 x 10^24
B30ppm  = 3 * B10ppm;
B60ppm  = 6 * B10ppm;
B90ppm  = 9 * B10ppm;
B120ppm  = 12 * B10ppm;

%seção de choque de material sem boro
SigmaCHNO = C + H + N + O;

%seção de choque de material com boro 10ppm
SigmaT10 = SigmaCHNO + B10ppm;
fprintf('MinMax sem e com Boro  10: (%f, %f) (%f, %f)\n', min(SigmaCHNO), max(SigmaCHNO), min(B10ppm), max(B10ppm));
dlmwrite('Tecido2.XST.10ppm.dat', SigmaT10, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 30ppm
SigmaT30 = SigmaCHNO + B30ppm;
fprintf('MinMax sem e com Boro  30: (%f, %f) (%f, %f)\n', min(SigmaCHNO), max(SigmaCHNO), min(B30ppm), max(B30ppm));
dlmwrite('Tecido2.XST.30ppm.dat', SigmaT30, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 60ppm
SigmaT60 = SigmaCHNO + B60ppm;
fprintf('MinMax sem e com Boro  60: (%f, %f) (%f, %f)\n', min(SigmaCHNO), max(SigmaCHNO), min(B60ppm), max(B60ppm));
dlmwrite('Tecido2.XST.60ppm.dat', SigmaT60, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 90ppm
SigmaT90 = SigmaCHNO + B90ppm;
fprintf('MinMax sem e com Boro  90: (%f, %f) (%f, %f)\n', min(SigmaCHNO), max(SigmaCHNO), min(B90ppm), max(B90ppm));
dlmwrite('Tecido2.XST.90ppm.dat', SigmaT90, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 120ppm
SigmaT120 = SigmaCHNO + B120ppm;
fprintf('MinMax sem e com Boro 120: (%f, %f) (%f, %f)\n', min(SigmaCHNO), max(SigmaCHNO), min(B120ppm), max(B120ppm));
dlmwrite('Tecido2.XST.120ppm.dat', SigmaT120, 'delimiter','\t', 'precision',10);

