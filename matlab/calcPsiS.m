% Calcula o Fluxo Angular Espalhado (PsiS_m)
% f = Sigma .* Epsilon .* (C * (omega .* psi))
clear; clc;


N = 4; %grau do método SN (4,6,8,16)
% Carrega as ordenadas discretas: mu, eta, xi, omega
ords = csvread(sprintf('ordenadas_%2d.csv', N));
mu = ords(:,1); eta = ords(:,2); w = ords(:,4);
clear ords;

%carga dos momentos de seção de choque
X0 = 1; X1 = 2; X2 = 3; X3 = 4;
Sigma = [X0; X1;X1; X2;X2;X2;X2; X3;X3;X3;X3;X3;X3;];

Epsilon = calcCoefExt(mu, eta);
epsilon = Epsilon(:,1);

C = calcCoefInt(mu, eta, w);

omega = w;

psiIn = w;

psi = calcPsi(Sigma, epsilon, C, omega, psiIn);

[rows, cols] = size(psi); %verifica se as dimensões estão corretas
assert(rows == 13 && cols == 1);

disp('fim');


%==========================================================================
function psi = calcPsi(Sigma, Epsilon, C, omega, psiIn)
    psi = Sigma .* Epsilon .* (C * (omega .* psiIn));
end
function r = calcCoefExt(mu, eta)
    M = length(mu);
    r = zeros(13,M);
    
    r(1,:) = 0.25;                                              %Ordem 0
    
    r(2,:) = 0.75*mu;                                           %Ordem 1
    r(3,:) = 0.75*eta;                                          %Ordem 1
    
    r(4,:) = 1.25 -1.875*mu.^2 -1.875*eta.^2;
    r(5,:) = 3.75 * mu .* eta;                                  %Ordem 2
    r(6,:) = 3.75*mu.^2 + 1.875*eta.^2 - 1.875;					%Ordem 2
    r(7,:) = 3.75*eta.^2 + 1.875*mu.^2 - 1.875;					%Ordem 2

    r(8,:) = 10.5 * mu - 13.125*mu.^3 - 13.125*mu.*eta.^2;		%Ordem 3
    r(9,:) = 10.5 * eta - 13.125*eta.^3 - 13.125*eta.*mu.^2;	%Ordem 3
    r(10,:) = 13.125 * eta.^3 + 26.25*eta.*mu.^2 - 13.125*eta;	%Ordem 3
    r(11,:) = 13.125 * mu.^3 + 26.25*mu.*eta.^2 - 13.125*mu;	%Ordem 3
    r(12,:) = 17.5*mu.^3 + 13.125*mu.*eta.^2 - 13.125*mu;		%Ordem 3
    r(13,:) = 17.5*eta.^3 + 13.125*eta.*mu.^2 - 13.125*eta;     %Ordem 3
end
function r = calcCoefInt(mu, eta, w)
    M = length(mu);
    r = zeros(13,M);
    
    r(1,:) = w;                                                 %Ordem 0

    r(2,:) = mu .* w;                                           %Ordem 1
    r(3,:) = eta .* w;                                          %Ordem 1

    r(4,:) = w;													%Ordem 2
    r(5,:) = mu .* eta .* w;									%Ordem 2
    r(6,:) = mu.^2 .* w;                 						%Ordem 2
    r(7,:) = eta.^2 .* w;                						%Ordem 2

    r(8,:) = mu .* w;											%Ordem 3
    r(9,:) = eta .* w;											%Ordem 3
    r(10,:)= mu.^2 .* eta .* w;									%Ordem 3
    r(11,:)= mu .* eta.^2 .* w;       							%Ordem 3
    r(12,:)= mu.^3 .* w;                						%Ordem 3
    r(13,:)= eta.^3 .* w;               						%Ordem 3
end
