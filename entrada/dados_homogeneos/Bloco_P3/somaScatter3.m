% =========================================================================
% Momento de Seção de Choque de Espalhamento Anisotrópico (monento 3)
% Material: Equivalente (Sadio)
% =========================================================================
clear; clc; close all;

C = dlmread('macroCarbP3.dat');
H = dlmread('macroHidrogP3.dat');
N = dlmread('macroNitrogp3.dat');
O = dlmread('macroOxigP3.dat');

SigmaS3 = (C + H + N + O) / 7.0;

dlmwrite('Tecido1.XS3.dat', SigmaS3, 'delimiter','\t', 'precision',10);

