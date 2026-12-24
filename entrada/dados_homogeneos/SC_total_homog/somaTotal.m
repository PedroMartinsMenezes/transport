clear; clc; close all;

C = dlmread('macrototalcarb.dat');
H = dlmread('macrototalhidrog.dat');
N = dlmread('macrototalnitrog.dat');
O = dlmread('macrototaloxig.dat');

SigmaT = C + H + N + O;

%seção de choque de material sem boro
dlmwrite('Tecido1.XST.dat', SigmaT, 'delimiter','\t', 'precision',10);

%seção de choque de material sem boro (ampliação 3x)
dlmwrite('Tecido1.XST.3.dat', 3*SigmaT, 'delimiter','\t', 'precision',10);

%seção de choque de material sem boro (ampliação 6x)
dlmwrite('Tecido1.XST.6.dat', 6*SigmaT, 'delimiter','\t', 'precision',10);

%seção de choque de material sem boro (ampliação 9x)
dlmwrite('Tecido1.XST.9.dat', 9*SigmaT, 'delimiter','\t', 'precision',10);

%seção de choque de material sem boro (ampliação 12x)
dlmwrite('Tecido1.XST.12.dat', 12*SigmaT, 'delimiter','\t', 'precision',10);

