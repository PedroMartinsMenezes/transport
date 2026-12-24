% =========================================================================
% Seção de Choque de Espalhamento Isotrópico (momento 2)
% Material: Equivalente (com Boro)
% =========================================================================
clear; clc; close all;

C = dlmread('macroCarbP2.dat');     %Seção de Choque Macro (Carbono)
H = dlmread('macroHidrogP2.dat');   %Seção de Choque Macro (Hidrogênio)
N = dlmread('macroNitrogP2.dat');   %Seção de Choque Macro (Nitrogênio)
O = dlmread('macroOxigP2.dat');     %Seção de Choque Macro (Oxigênio)
b = dlmread('micro_boro_P2.txt');   %Seção de Choque Micro (Boro)

%densidades do Boro
B10ppm  = 5.57E-7 * b;
B30ppm  = 3 * B10ppm;
B60ppm  = 6 * B10ppm;
B90ppm  = 9 * B10ppm;
B120ppm  = 12 * B10ppm;

%seção de choque de material com boro 10ppm
SigmaS2_10 = (C + H + N + O + B10ppm) / 5.0;
dlmwrite('Tecido2.XS2.10ppm.dat', SigmaS2_10, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 30ppm
SigmaS2_30 = (C + H + N + O + B30ppm) / 5.0;
dlmwrite('Tecido2.XS2.30ppm.dat', SigmaS2_30, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 60ppm
SigmaS2_60 = (C + H + N + O + B60ppm) / 5.0;
dlmwrite('Tecido2.XS2.60ppm.dat', SigmaS2_60, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 90ppm
SigmaS2_90 = (C + H + N + O + B90ppm) / 5.0;
dlmwrite('Tecido2.XS2.90ppm.dat', SigmaS2_90, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 120ppm
SigmaS2_120 = (C + H + N + O + B120ppm) / 5.0;
dlmwrite('Tecido2.XS2.120ppm.dat', SigmaS2_120, 'delimiter','\t', 'precision',10);

