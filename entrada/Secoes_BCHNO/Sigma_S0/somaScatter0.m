% =========================================================================
% Seção de Choque de Espalhamento Isotrópico (momento 0)
% Material: Equivalente (com Boro)
% =========================================================================
clear; clc; close all;

C = dlmread('macroCarbP0.dat');
H = dlmread('macroHidrogP0.dat');
N = dlmread('macroNitrogP0.dat');
O = dlmread('macroOxigP0.dat');
b = dlmread('micro_boro_P0.txt');

%densidades do Boro
B10ppm  = 5.57E-7 * b;
B30ppm  = 3 * B10ppm;
B60ppm  = 6 * B10ppm;
B90ppm  = 9 * B10ppm;
B120ppm  = 12 * B10ppm;

%seção de choque de material com boro 10ppm
SigmaS0_10 = (C + H + N + O + B10ppm) / 1.0;
dlmwrite('Tecido2.XS0.10ppm.dat', SigmaS0_10, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 30ppm
SigmaS0_30 = (C + H + N + O + B30ppm) / 1.0;
dlmwrite('Tecido2.XS0.30ppm.dat', SigmaS0_30, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 60ppm
SigmaS0_60 = (C + H + N + O + B60ppm) / 1.0;
dlmwrite('Tecido2.XS0.60ppm.dat', SigmaS0_60, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 90ppm
SigmaS0_90 = (C + H + N + O + B90ppm) / 1.0;
dlmwrite('Tecido2.XS0.90ppm.dat', SigmaS0_90, 'delimiter','\t', 'precision',10);

%seção de choque de material com boro 120ppm
SigmaS0_120 = (C + H + N + O + B120ppm) / 1.0;
dlmwrite('Tecido2.XS0.120ppm.dat', SigmaS0_120, 'delimiter','\t', 'precision',10);

