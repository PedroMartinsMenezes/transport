function lab()
    clear; clc; close all;        
    %Quadratura S4   
    getOrdinates(0.3500212, 4);    
	%Quadratura S6
    getOrdinates(0.2666355, 6);
	%Quadratura S8
    getOrdinates(0.2182179, 8);
    %Quadratura S10
    %getOrdinates(0, 10); %não fornecido
    %Quadratura S12
    %getOrdinates(0.1672126, 12); %TODO: pegar os pesos 
    %Quadratura S16 
    getOrdinates(0.1389568, 16);
    
    Scatter2D();
end

%Verifica a expressão do scatter em notação matricial 
function Scatter2D()
    L = 13;
    M = 12;
    SigT = ones(L, 1);  %Seção de choque
    K = ones(M, L);     %Coeficientes externos
    C = ones(L, M);     %Coeficientes internos
    f0 = ones(M, 1);    %Fluxo de entrada
    
    f = K * C * f0;     %Fluxo de saída
    
    %Verifica se as dimensões do fluxo angular estão OK
    [rows, cols] = size(f);    
    assert((rows == M) && (cols == 1));
    disp('Scatter2D OK');
end

% Avalia a equação 4.8
function muI = getOrdinate(i, mu1, N)
    C = 2*(1 - 3*mu1^2)/(N - 2);
    muI = sqrt(mu1^2 + (i - 1)*C);    
end

% Valores da tabela 4.1
function r = getOrdinates(mu1, N)
    fprintf('\nQuadratura S%d. mu1(%.7f)\n', N, mu1);
    M = N*(N+2)/2;
    tabela = zeros(M, 3);
    n = N/2;
    %calcula as coordenadas simétricas ------------------------------------
    coords = zeros(1, n);
    for i = 1:n
        coords(i) = getOrdinate(i, mu1, N);        
    end
    %----------------------------------------------------------------------
    index = 1;
    nivel = 1;
    %exibe as componentes mu e eta dos vetores ômega da quadratura
    while nivel <= n
        for i1 = 1:n        
            for i2 = 1:n
                if (i1 + i2 == nivel+1)
					mu = coords(i1);
					eta = coords(i2);
					xi = sqrt(1 - mu^2 - eta^2);
                    tabela(index,:) = [mu, eta, xi];
                    fprintf('[%2d](mu,eta,xi) = %.7f %.7f %.7f\n', index, mu, eta, xi);
                    index = index + 1;
                end
            end
        end
        nivel = nivel + 1;
    end
    %preenche os quadrantes Q2, Q3 e Q4
    m = M/4;
    tabela(1+1*m : 2*m, 1) = -tabela(1 : m, 1); %Q2 mu
    tabela(1+1*m : 2*m, 2) =  tabela(1 : m, 2); %Q2 eta
    tabela(1+1*m : 2*m, 3) =  tabela(1 : m, 3); %Q2 xi
    tabela(1+2*m : 3*m, 1) = -tabela(1 : m, 1); %Q3 mu
    tabela(1+2*m : 3*m, 2) = -tabela(1 : m, 2); %Q3 eta
    tabela(1+2*m : 3*m, 3) =  tabela(1 : m, 3); %Q3 xi
    tabela(1+3*m : 4*m, 1) =  tabela(1 : m, 1); %Q4 mu
    tabela(1+3*m : 4*m, 2) = -tabela(1 : m, 2); %Q4 eta
    tabela(1+3*m : 4*m, 3) =  tabela(1 : m, 3); %Q4 xi
    
    csvwrite(sprintf('ordenadas_%2d.csv', N), tabela);
end
