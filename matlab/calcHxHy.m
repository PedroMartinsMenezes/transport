% Calcula os valores de Hx e Hy para produzir fluxos não negativos
clear; clc;

sx= 6;  % largura do domínio
sy = 6; % altura do domínio

%leitura das G=30 seções de choque com os maiores valores
%sigTpath = '../Entrada/Secoes_BCHNO/Sigma_T/Tecido2.XST.120ppm.dat';
sigTpath = '../Entrada/dados_homogeneos/SC_total_homog/Tecido1.XST.dat';
SigT = dlmread(sigTpath)';
maxSigT = max(SigT);

%Para garatir a geração de fluxos não negativos (psi >= 0) temos:
%   h < 2*ord/SigT

%Procuramos o menor valor para o lado direito da igualdade, logo:
% minOrd = min(ord) para cada direção m de ord(M)
% maxSigT = max(SigT) para cada grupo g de SigT(G)
% minRHS = 2*minOrd/maxSigT
% Caso h < minRHS temos a garantia de geração de fluxo não negativo

for ordem = [4, 6, 8, 16]
    %leitura das direções e pesos da quadratura
    quadraturaPath = sprintf('../Entrada/Lq%02d.dat', ordem);
    quadratura = dlmread(quadraturaPath, '\t', 6, 0);
    minMu = min(quadratura(:,1));
    minEta = min(quadratura(:,2));
    minOrd = min(minMu, minEta);
    %quanto maior o SigT
    h = 2*minOrd  / maxSigT;
    nx = ceil(sx / h);
    ny = ceil(sy / h);
    
    %fprintf('S%02d: Grade(%.1f x %.1f) h(%f x %f) Resolução(%d, %d)\n', ...
    %        ordem, sx, sy, h, h, nx, ny);
end

clear;
ex=2.1821789999999996;
psiVin=0.00000000000000000;
ey=2.1821789999999996;
psiHin=0.0043808238555760942;
psiS=0.0021453239791698192;
psiExt=0.00000000000000000;
sigT=0.091725050000000002;
psiC=0.0021453239791698192;

psiC = (ex * psiVin + ey * psiHin + psiS + psiExt) / (ex + ey + sigT);
psiVout = 2 * psiC - psiVin;
psiHout = 2 * psiC - psiHin;

fprintf('ex = %f; psiVin = %f; ey = %f; psiHin = %f; psiS = %f; psiExt = %f; sigT = %f; psiC = %f\n', ex, psiVin, ey, psiHin, psiS, psiExt, sigT, psiC)
fprintf('psiC: %f\n', psiC);
fprintf('psiVout: %f\n', psiVout);
fprintf('psiHout: %f\n', psiHout);

disp('Fim');


