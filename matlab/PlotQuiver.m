clear; clc;

%calcula os cossenos e senos das 12 direções
t = (2*pi/12)*(0:11);
c = cos(t); s = sin(t);

N = 5; %define a resolução ((N+1)/2) da malha principal (malha central)

% aloca as coordenadas 5x5 para os nós dos centros
[CX,CY] = meshgrid(1 : 2: N  , 1 : 2: N  );
% aloca as coordenadas 5x6 para os nós das faces verticais
[VX,VY] = meshgrid(0 : 2: N+1, 1 : 2: N  );
% aloca as coordenadas 6x5 para os nós das faces horizontais
[HX,HY] = meshgrid(1 : 2: N  , 0 : 2: N+1);

%aloca as incógnitas para os nós dos centros, faces verticais e horizontais 
CDX = CX; CDY = CY;     VDX = VX; VDY = VY;     HDX = HX; HDY = HY;

h = plotAngularFluxo(1,t,c,s,CDX,CDY,VDX,VDY,HDX,HDY,CX,CY,VX,VY,HX,HY);
%saveas3(h, '..\..\..\..\Latex\figuras\FluxosAngularesPsiC', 'pdf', 8, 8);
savePDF('..\..\..\..\Latex\figuras\FluxosAngularesPsiC.pdf');

h = plotAngularFluxo(2,t,c,s,CDX,CDY,VDX,VDY,HDX,HDY,CX,CY,VX,VY,HX,HY);
%saveas3(h, '..\..\..\..\Latex\figuras\FluxosAngularesPsiV', 'pdf', 8, 8);
savePDF('..\..\..\..\Latex\figuras\FluxosAngularesPsiV.pdf');
disp('Fim');

h = plotAngularFluxo(3,t,c,s,CDX,CDY,VDX,VDY,HDX,HDY,CX,CY,VX,VY,HX,HY);
%saveas3(h, '..\..\..\..\Latex\figuras\FluxosAngularesPsiH', 'pdf', 8, 8);
savePDF('..\..\..\..\Latex\figuras\FluxosAngularesPsiH.pdf');

disp('Fim');

