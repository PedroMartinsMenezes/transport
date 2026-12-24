% =========================================================================
% Momento de Seção de Choque de Espalhamento Anisotrópico (monento 2)
% Material: Equivalente (Sadio)
% =========================================================================
clear; clc; close all;

C = dlmread('macroCarbP2.dat');
H = dlmread('macroHidrogP2.dat');
N = dlmread('macroNitrogP2.dat');
O = dlmread('macroOxigP2.dat');

SigmaS2 = (C + H + N + O) / 5.0;

dlmwrite('Tecido1.XS2.dat', SigmaS2, 'delimiter','\t', 'precision',10);

