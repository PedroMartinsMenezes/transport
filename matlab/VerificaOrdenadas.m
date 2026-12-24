%Verifica se as ordenadas discretas são unitárias
clear; clc; close all;

s4.omega1 = [0.3500212, 0.3500212];
s4.omega2 = [0.3500212,	0.8688903];
s4.omega3 = [0.8688903,	0.3500212];

fprintf("Omega1: Length: %f\n", norm(s4.omega1));
fprintf("Omega2: Length: %f\n", norm(s4.omega2));
fprintf("Omega3: Length: %f\n", norm(s4.omega3));

