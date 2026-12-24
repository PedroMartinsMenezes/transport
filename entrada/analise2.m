% =========================================================================
% Compara os arquivos com Boro e sem Boro
% =========================================================================
clear; clc; close all;

% XST =====================================================================
XST = dlmread('dados_homogeneos/SC_total_homog/Tecido1.XST.dat', '\t', 0, 0);
exibeLine(1, XST, 'Tecido sem Boro: SigmaT', 'g', '\Sigma_t');
XST_nok = dlmread('Secoes_BCHNO/Sigma_T/micro_total_boro10.txt', '\t', 0, 0);
exibeLine(2, XST_nok, 'Tecido com Boro: SigmaT', 'g', '\Sigma_t');

% XS0 =====================================================================
XS0 = dlmread('dados_homogeneos/Bloco_P0/Tecido1.XS0.dat', '\t', 0, 0);
XS0_nok = dlmread('Secoes_BCHNO/Sigma_S0/Tecido2.XS0.10ppm.dat', '\t', 0, 0);
XS0_dif = abs(XS0 - XS0_nok);
[rows,cols] = size(XS0);

maxdif = max(max(XS0_dif));

fprintf('Tecido1.XS0 -------------------------------------------------\n');
fprintf('Valores min max de 1 (MeV): %.15f, %.15f\n', min(min(XS0)), max(max(XS0)));
fprintf('Valores min max de 2 (MeV): %.15f, %.15f\n', min(min(XS0_nok)), max(max(XS0_nok)));
fprintf('Máxima diferença     (MeV): %.15f. Menor que 1e-5: %d\n', maxdif, (maxdif < 1e-5));

exibeSurf(10, XS0, 'Tecido1.XS0 (Entrada 1)', 'g', 'g"');
exibeSurf(11, XS0_nok, 'Tecido1.XS0 (Entrada 2)', 'g', 'g"');
exibeSurf(12, XS0_dif, 'Tecido1.XS0 (Diferença)', 'g', 'g"');

% XS1 =====================================================================
XS1 = dlmread('dados_homogeneos/Bloco_P1/Tecido1.XS1.dat', '\t', 0, 0);
XS1_nok = dlmread('Secoes_BCHNO/Sigma_S1/Tecido2.XS1.10ppm.dat', '\t', 0, 0);
%XS1_nok = (1/3) * XS1_nok; %pulo do gato
XS1_dif = abs(XS1 - XS1_nok);
[rows,cols] = size(XS1);

maxdif = max(max(XS1_dif));

fprintf('Tecido1.XS1 -------------------------------------------------\n');
fprintf('Valores min max de 1 (MeV): %.15f, %.15f\n', min(min(XS1)), max(max(XS1)));
fprintf('Valores min max de 2 (MeV): %.15f, %.15f\n', min(min(XS1_nok)), max(max(XS1_nok)));
fprintf('Máxima diferença     (MeV): %.15f. Menor que 1e-5: %d\n', maxdif, (maxdif < 1e-5));

exibeSurf(20, XS1, 'Tecido1.XS1 (Entrada 1)', 'g', 'g"');
exibeSurf(21, XS1_nok, 'Tecido1.XS1 (Entrada 2)', 'g', 'g"');
exibeSurf(22, XS1_dif, 'Tecido1.XS1 (Diferença)', 'g', 'g"');

% XS2 =====================================================================
XS2 = dlmread('dados_homogeneos/Bloco_P2/Tecido1.XS2.dat', '\t', 0, 0);
XS2_nok = dlmread('Secoes_BCHNO/Sigma_S2/Tecido2.XS2.10ppm.dat', '\t', 0, 0);
%XS2_nok = (1/5) * XS2_nok; %pulo do gato
XS2_dif = abs(XS2 - XS2_nok);
[rows,cols] = size(XS2);

maxdif = max(max(XS2_dif));

fprintf('Tecido1.XS2 -------------------------------------------------\n');
fprintf('Valores min max de 1 (MeV): %.15f, %.15f\n', min(min(XS2)), max(max(XS2)));
fprintf('Valores min max de 2 (MeV): %.15f, %.15f\n', min(min(XS2_nok)), max(max(XS2_nok)));
fprintf('Máxima diferença     (MeV): %.15f. Menor que 1e-5: %d\n', maxdif, (maxdif < 1e-5));

exibeSurf(30, XS2, 'Tecido1.XS2 (Entrada 1)', 'g', 'g"');
exibeSurf(31, XS2_nok, 'Tecido1.XS2 (Entrada 2)', 'g', 'g"');
exibeSurf(32, XS2_dif, 'Tecido1.XS2 (Diferença)', 'g', 'g"');

% XS3 =====================================================================
XS3 = dlmread('dados_homogeneos/Bloco_P3/Tecido1.XS3.dat', '\t', 0, 0);
XS3_nok = dlmread('Secoes_BCHNO/Sigma_S3/Tecido2.XS3.10ppm.dat', '\t', 0, 0);
%XS3_nok = (1/7) * XS3_nok; %pulo do gato
XS3_dif = abs(XS3 - XS3_nok);
[rows,cols] = size(XS3);

maxdif = max(max(XS3_dif));

fprintf('Tecido1.XS3 -------------------------------------------------\n');
fprintf('Valores min max de 1 (MeV): %.15f, %.15f\n', min(min(XS3)), max(max(XS3)));
fprintf('Valores min max de 2 (MeV): %.15f, %.15f\n', min(min(XS3_nok)), max(max(XS3_nok)));
fprintf('Máxima diferença     (MeV): %.15f. Menor que 1e-5: %d\n', maxdif, (maxdif < 1e-5));

exibeSurf(40, XS3, 'Tecido1.XS3 (Entrada 1)', 'g', 'g"');
exibeSurf(41, XS3_nok, 'Tecido1.XS3 (Entrada 2)', 'g', 'g"');
exibeSurf(42, XS3_dif, 'Tecido1.XS3 (Diferença)', 'g', 'g"');
% =========================================================================

