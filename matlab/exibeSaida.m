% Exibe a saída da função Z(X,Y)
%   figura   :   número da figura
%   titulo   :   título da figura e gráfico
%   X,Y      :   matrizes do domínio
%   Z        :   matriz da função Z(X,Y)
%   lx,ly,lz :   rótulos dos eixos X,Y,Z
%   zmin,zmax:   intervalos min e max do eixo Z
%   az,el    :   ângulos de azimute e elevação da câmera (ex: -37.5,30)
function exibeSaida(figura, titulo, X, Y, Z, lx, ly, lz, zmin, zmax, az, el)
    figure(figura); 
    set(gcf,'name',titulo);
    surf(X,Y,Z, 'EdgeAlpha',0.1);
    xlabel(lx); ylabel(ly); zlabel(lz); title(titulo);
    axis([0,1,0,1,zmin,zmax]);
    view(az, el); 
end

