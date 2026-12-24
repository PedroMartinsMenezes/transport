function [D,x] = chebdecalage(N,Lmax,Lmin)
%quand on résout sur un intervalle [Lmin,Lmax] aute que [-1,1]
  [Dcheb,scheb] = cheb(N);
  k1 = (Lmax - Lmin)/2;
  k2 = (Lmax + Lmin)/2;
  x = k2 + k1*scheb;
  D = Dcheb/k1;
  