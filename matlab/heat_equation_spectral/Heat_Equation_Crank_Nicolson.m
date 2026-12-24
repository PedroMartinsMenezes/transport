% This MATLAB code is written on june the 1st 2018 to solve the 2D 
% instationnary heat equation. spacial scheme : spectral collocation, time
% stepping scheme : Crank Nicolson
% Code writen by slim KADDECHE
clear; clc; close all;
tic
%% INPUT PARAMETERS
Xmax=1; % x maximal value
Xmin=0; % x maximal value
Ymax=1; % x maximal value
Ymin=0; % x maximal value
Nx=31;Ny=31; % number of collocation points in both x and y directions
dt=0.001; % time step value
tol=1.e-6; % precison on the staionnary solution
%% END OF INPUT PARAMETERS
% 1D derivative matrixes (see cheb.m and Threfethen book)
N1x=Nx+1; [Dx,x] = chebdecalage(Nx,Xmax,Xmin); 
D1_x = Dx; D2_x = Dx^2; I_x = eye(N1x);
N1y=Ny+1; [Dy,y] = chebdecalage(Ny,Ymax,Ymin); 
D1_y = Dy; D2_y = Dy^2; I_y = eye(N1y);
% Meshgrid
[xx,yy] = meshgrid(x,y); xxv = xx(:); yyv = yy(:);
%% INPUT : the heat generation source
q0=10; % if not source term : q0=0
Q=q0*sin(xxv).*cos(yyv); % for example
Biymax=2; % the Biot number on ymax
Biymin=0; % the Biot number on ymon
%%
% 2D derivative matrixes                       
D1x=kron(D1_x,I_y); % First order x-derivative
D1y=kron(I_x,D1_y); % First order y-derivative
D2xy=D1x*D1y;
D2x=kron(D2_x,I_y); % Second order x-derivative
D2y=kron(I_x,D2_y); % Second order y-derivative
L2 = D2x+D2y; % 2D Laplacian
Ixy=eye(N1x*N1y); % 2D identity matrix
Oxy=0*Ixy; % 2D zero matrix
% Location of the boundaries
b = find(xx==Xmin | xx==Xmax | yy==Ymin | yy==Ymax);
bx = find(xx==Xmin | xx==Xmax);
by = find(yy==Ymin | yy==Ymax);
bxmin = find((xx==Xmin));
bxmax = find((xx==Xmax));
bymin = find(yy==Ymin);
bymax = find(yy==Ymax);
% Initial conditions
uo=zeros(N1x*N1y,1);
vo=zeros(N1x*N1y,1);
po=zeros(N1x*N1y,1);
To=zeros(N1x*N1y,1);
convergence_speed  = 1; it = 0;
while convergence_speed  > tol                 
    % Operator of the temperature equation
    AT=(dt/2)*L2-Ixy;
    % Enforce boundary condition on the operator
    AT(bxmax,:) = Oxy(bxmax,:); AT(bxmax,:) = Ixy(bxmax,:);
    AT(bxmin,:) = Oxy(bxmin,:); AT(bxmin,:) = Ixy(bxmin,:);
    AT(bymax,:) = Oxy(bymax,:); AT(bymax,:) =  D1y(bymax,:)+Biymax*Ixy(bymax,:);
    AT(bymin,:) = Oxy(bymin,:); AT(bymin,:) = D1y(bymin,:)-Biymin*Ixy(bymin,:);
    % Right hand source rhs
    rhsT=-((dt/2)*L2+Ixy)*To-dt*Q;
    % Enforce boundary condition on rhs
    rhsT(bxmin)=1;
    rhsT(bxmax)=0;
    rhsT(bymin)=0;
    rhsT(bymax)=0;
    % Solution at it*dt
    Tn=AT\rhsT;
    % Convergence test
    convergence_speed = abs(norm(abs(Tn-To),inf));
    % Actualisation of T 
    To=Tn;
    it=it+1;
end
% Plot and validation
T=Tn; 
TT = reshape(T,N1y,N1x);
% Interpolation on a finer mesh
[xxx,yyy] = meshgrid(Xmin:.001:Xmax,Ymin:.001:Ymax);
TTT = interp2(xx,yy,TT,xxx,yyy,'spline');
%PLOT
figure(1),
surf(xxx,yyy,TTT, 'EdgeColor','none'); 
view([0 90])
axis equal tight
title('Isovalues of T')
xlabel('x');
ylabel('y');
colorbar
%
computation_time=toc;

fprintf('Fim\n');