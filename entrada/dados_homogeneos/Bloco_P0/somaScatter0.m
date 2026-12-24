% =========================================================================
% Seção de Choque de Espalhamento Isotrópico (monento 0)
% Material: Equivalente (Sadio)
% =========================================================================
clear; clc; close all;

C = dlmread('macroCarbP0.dat');
H = dlmread('macroHidrogP0.dat');
N = dlmread('macroNitrogP0.dat');
O = dlmread('macroOxigP0.dat');

SigmaS0 = (C + H + N + O) / 1.0;

dlmwrite('Tecido1.XS0.dat', SigmaS0, 'delimiter','\t', 'precision',10);

