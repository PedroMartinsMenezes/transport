% =========================================================================
% Momento de Seção de Choque de Espalhamento Anisotrópico (monento 1)
% Material: Equivalente (Sadio)
% =========================================================================
clear; clc; close all;

C = dlmread('macroCarbP1.dat');
H = dlmread('macroHidrogP1.dat');
N = dlmread('macroNitrogP1.dat');
O = dlmread('macroOxigP1.dat');

SigmaS1 = (C + H + N + O) / 3.0;

dlmwrite('Tecido1.XS1.dat', SigmaS1, 'delimiter','\t', 'precision',10);

