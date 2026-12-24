clear; clc; close all;

%coeficientes Klm (OK)
Klm = @(l,m) sqrt(((2*l+1)*factorial(l-m))/(4*pi*factorial(l+m)));

%TODO Ignorar este
%coeficiente do polinômio de legendre associado P(l,m,mu)
coefPlm = @(l,m) 4*pi/(2*l+1);

L = 3;
M = 2*L + 1;
cYlm = zeros(L,M);
cPlm = zeros(L,M);
cPl = zeros(L);

% cálculo dos coeficientes
for l = [0:3]   
   for m = [-l:l]
        cYlm(1+l,1+L+m) = Klm(l,m);
        cPlm(1+l,1+L+m) = coefPlm(l,m);
        
        fprintf('(l,m) = (%d,%2d). Klm: %f. cPlm: %f\n', ...
            l, m, cYlm(1+l,1+L+m), cPlm(1+l,1+L+m));
   end
   fprintf('\n');
end
