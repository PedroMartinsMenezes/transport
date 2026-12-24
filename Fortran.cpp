#include "Dimension.h"
#include "Config.h"

extern Config config;
extern Dimension2<double> SigT;		//Seção de Choque Total (Total Cross Section: Sigma_t) do material e grupo de energia.
extern Dimension5<double> sExt;		//Fluxos Angulares Externos (Psi ext)
extern Dimension5<double> psiV;		//Fluxos Angulares nas faces verticais (Psi X)
extern Dimension5<double> psiH;		//Fluxos Angulares nas faces horizontais (Psi Y)
extern Dimension5<double> psiF;		//Fluxos Angulares nas faces frontais (Psi Z)
extern Dimension5<double> psi;			//Fluxos Angulares nos centros dos nós (Psi)
extern Dimension1<double> mu;			//Componentes X das ordenadas (Mu)
extern Dimension1<double> eta;			//Componentes Y das ordenadas (Eta)

Dimension1<int> MacroStartX;	//lê as posições inicias de varredura horizontal pra direita (2 2 2) (MacroStartX)
Dimension1<int> MacroEndX;		//lê as posições finais de varredura horizontal pra esquerda (4 4 4) (ScanLineEnd)
Dimension1<int> MacroNx;		//Interva-los da i-ésima região X do domínio retangular (10 10 10)
Dimension1<int> MacroNy;		//Interva-los da j-ésima região Y do domínio retangular (10 10 10)
Dimension1<double> MacroHx;		//Tamanho (cm) da i-ésima região X do domínio retangular (2 2 2)
Dimension1<double> MacroHy;		//Tamanho (cm) da j-ésima região Y do domínio retangular (2 2 2)
Dimension1<double> MicroHx;		//Tamanho (cm) do intervalo da i-ésima região X do domínio retangular (.2 .2 .2)
Dimension1<double> MicroHy;		//Tamanho (cm) do intervalo da i-ésima região X do domínio retangular (.2 .2 .2)
Dimension1<int> MicroEndX;		//Posições finais de X na malha fina para cada região (0, 10, 20, 30, 0)
Dimension1<int> MicroEndY;		//Posições finais de Y na malha fina para cada região (0, 10, 20, 30, 0)


//versão do Fortran
void Sweep2D_Fortran(int g, int q)
{
	int M = config.quadratura.direcoes;
	int fx = (q == 0 || q == 3) ? 0 : 1; //q= 0,1,2,3 -> fx= 0 1 1 0
	int fy = (q == 0 || q == 1) ? 0 : 1; //q= 0,1,2,3 -> fy= 0 0 1 1
	int by = 5 - 2;
	int YBeg = 1 + fy * (by - 1);
	int YEnd = 1 + (1-fy) * (by - 1);
	int YInc = 1 - 2 * fy;

	for (int Y = YBeg; Y != YEnd + YInc; Y += YInc) {
		#pragma region
		int minI = MacroStartX(Y);
		int maxI = MacroEndX(Y);
		double hy = MicroHy(Y);
		int minJ = MicroEndY(Y) - MacroNy(Y)+1;
		int maxJ = MicroEndY(Y);
		int XBeg = (1 - fx)*minI + fx * maxI;
		int XEnd = (1 - fx)*maxI + fx * minI;
		int XInc = 1 - 2 * fx;
		int ybeg = (1 - fy)*minJ + fy * maxJ;
		int yend = (1 - fy)*maxJ + fy * minJ;
		int yinc = 1 - 2 * fy;
		#pragma endregion
		for (int X = XBeg-1; X != XEnd - 1 + XInc; X += XInc) {
			#pragma region
			int zona = 1; // MacroZonas(Y, X) - 1;
			double sigT = SigT(zona, g);
			double hx = MicroHx(X);
			double dx = 2 / hx, dy = 2 / hy;
			int LINFX = MicroEndX(X) - MacroNx(X)+1;
			int LSUPX = MicroEndX(X);
			int xbeg = (1 - fx)*LINFX + fx * LSUPX;
			int xend = (1 - fx)*LSUPX + fx * LINFX;
			int xinc = 1 - 2 * fx;
			#pragma endregion
			for (int j = ybeg-1; j != yend-1+yinc; j += yinc) {
				#pragma region
				int jIn = j + fy;
				int jOut = j + 1 - fy;
				#pragma endregion
				for (int i = xbeg-1; i != xend-1+xinc; i += xinc) {
					int iOut = i + 1 - fx;
					int iIn = i + fx;
					//Iteração aos longo das M (1,2,3) direções do quadrante q (1,2,3,4)
					for (int m = 0; m < M; m++) {
						#pragma region
						double& psi_C   = psi(m, q, j, i, g);			//fluxo angular central
						double& psiVout = psiV(g, iOut, j,		m, q);	//fluxo angular emergente X
						double& psiVin  = psiV(g, iIn,	j,		m, q);	//fluxo angular incidente X
						double& psiHout = psiH(g, i,	jOut,	m, q);	//fluxo angular emergente Y
						double& psiHin  = psiH(g, i,	jIn,	m, q);	//fluxo angular incidente Y
						double& psiExt  = sExt(g, i,	j,		m, q);  //fluxo angular externo
						
						#pragma region Forma igual ao do código original
						//coeficiente comum
						const double d = mu(m) / hx + eta(m) / hy + 0.5*sigT;
						//coeficientes do cálculo do fluxo angular emergente face vertical
						const double a1 = mu(m)/hx - eta(m)/hy - 0.5*sigT;
						const double a2 = 2.0*eta(m)/hy;
						//calcula o fluxo angular emergente face vertical
						psiVout = (a1*psiVin + a2*psiHin + psi_C + psiExt) / d;
						//coeficientes do cálculo do fluxo angular emergente face horizontal
						const double b1 = eta(m)/hy - mu(m)/hx - 0.5*sigT;
						const double b2 = 2.0*mu(m)/hx;
						//calcula o fluxo angular emergente face horizontal
						psiHout = (b1*psiHin + b2*psiVin + psi_C + psiExt) / d;
						#pragma endregion
						
						#pragma region Forma igual ao do livro L&M
						//double ex = mu(m)*dx, ey = eta(m)*dy;
						//double psiC = (ex*psiVin + ey * psiHin + psi_C + psiExt) / (ex + ey + sigT);
						//psiVout = 2 * psiC - psiVin;
						//psiHout = 2 * psiC - psiHin;
						#pragma endregion
						
						#pragma endregion
					}
				}
			}
		}
	}
}
