% =========================================================================
% Seção de Choque de Espalhamento Isotrópico (momento 3)
% Material: Equivalente (com Boro)
% =========================================================================
clear; clc; close all;

C = dlmread('macroCarbP3.dat');     %Seção de Choque Macro (Carbono)
H = dlmread('macroHidrogP3.dat');   %Seção de Choque Macro (Hidrogênio)
N = dlmread('macroNitrogP3.dat');   %Seção de Choque Macro (Nitrogênio)
O = dlmread('macroOxigP3.dat');     %Seção de Choque Macro (Oxigênio)
b = dlmread('micro_boro_P3.txt');   %Seção de Choque Micro (Boro)

%densidades do Boro
B10ppm  = 5.57E-7 * b;
B30ppm  = 3 * B10ppm;
B60ppm  = 6 * B10ppm;
B90ppm  = 9 * B10ppm;
B120ppm  = 12 * B10ppm;

%seção de choque de material com boro 10ppm
SigmaS3_10 = (C + H + N + O + B10ppm) / 7.0;
dlmwrite('Tecido2.XS3.10ppm.dat', SigmaS3_10, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 30ppm
SigmaS3_30 = (C + H + N + O + B30ppm) / 7.0;
dlmwrite('Tecido2.XS3.30ppm.dat', SigmaS3_30, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 60ppm
SigmaS3_60 = (C + H + N + O + B60ppm) / 7.0;
dlmwrite('Tecido2.XS3.60ppm.dat', SigmaS3_60, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 90ppm
SigmaS3_90 = (C + H + N + O + B90ppm) / 7.0;
dlmwrite('Tecido2.XS3.90ppm.dat', SigmaS3_90, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 120ppm
SigmaS3_120 = (C + H + N + O + B120ppm) / 7.0;
dlmwrite('Tecido2.XS3.120ppm.dat', SigmaS3_120, 'delimiter','\t', 'precision',10);

