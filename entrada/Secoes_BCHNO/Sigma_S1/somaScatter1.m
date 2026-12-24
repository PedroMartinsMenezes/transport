% =========================================================================
% Seção de Choque de Espalhamento Isotrópico (momento 1)
% Material: Equivalente (com Boro)
% =========================================================================
clear; clc; close all;

C = dlmread('macroCarbP1.dat');     %Seção de Choque Macro (Carbono)
H = dlmread('macroHidrogP1.dat');   %Seção de Choque Macro (Hidrogênio)
N = dlmread('macroNitrogP1.dat');   %Seção de Choque Macro (Nitrogênio)
O = dlmread('macroOxigP1.dat');     %Seção de Choque Macro (Oxigênio)
b = dlmread('micro_boro_P1.txt');   %Seção de Choque Micro (Boro)

%densidades do Boro
B10ppm  = 5.57E-7 * b;
B30ppm  = 3 * B10ppm;
B60ppm  = 6 * B10ppm;
B90ppm  = 9 * B10ppm;
B120ppm  = 12 * B10ppm;

%seção de choque de material com boro 10ppm
SigmaS1_10 = (C + H + N + O + B10ppm) / 3.0;
dlmwrite('Tecido2.XS1.10ppm.dat', SigmaS1_10, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 30ppm
SigmaS1_30 = (C + H + N + O + B30ppm) / 3.0;
dlmwrite('Tecido2.XS1.30ppm.dat', SigmaS1_30, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 60ppm
SigmaS1_60 = (C + H + N + O + B60ppm) / 3.0;
dlmwrite('Tecido2.XS1.60ppm.dat', SigmaS1_60, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 90ppm
SigmaS1_90 = (C + H + N + O + B90ppm) / 3.0;
dlmwrite('Tecido2.XS1.90ppm.dat', SigmaS1_90, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 120ppm
SigmaS1_120 = (C + H + N + O + B120ppm) / 3.0;
dlmwrite('Tecido2.XS1.120ppm.dat', SigmaS1_120, 'delimiter','\t', 'precision',10);

