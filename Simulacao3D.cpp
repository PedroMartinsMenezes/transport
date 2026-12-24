#include "Simulacao3D.h"
#include "Config.h"
#include "Dimension.h"


extern Config config;
extern int nnx;
extern int nny;
extern int nnz;
extern int nx;
extern int ny;
extern int nz;

extern Dimension5<double> sExt;	
extern Dimension5<double> psiV;	
extern Dimension5<double> psiH;	
extern Dimension5<double> psiF;	
extern Dimension5<double> psi;

extern Dimension4<double> phi3V;	
extern Dimension4<double> phi3Vold;	
extern Dimension4<double> phi3H;	
extern Dimension4<double> phi3Hold;	
extern Dimension4<double> phi3F;	
extern Dimension4<double> phi3Fold;	

extern Dimension1<double> mu;
extern Dimension1<double> eta;
extern Dimension1<double> ksi;
extern Dimension1<double> w;

extern Dimension1<double> scatterCi;
extern Dimension1<double> scatterCe;

extern Dimension3<int> MicroZonas3D;
extern Dimension2<double> SigT;
extern Dimension2<double> SigA;

extern Dimension3<double> SigS0;
extern Dimension3<double> SigS1;
extern Dimension3<double> SigS2;
extern Dimension3<double> SigS3;

void CalcScalarFluxFaces3D(int g)
{
	int i, j, k, m, q, M = config.quadratura.ordenadas;
	double phiVin, phiVout, phiHout, phiHin, phiFout, phiFin;

	//#pragma omp parallel for shared(psiV, psiH, phiV, phiH, w, g) private(j, i, m, q, phiVin, phiVout, phiHin, phiHout)
	for (j = 0; j < nx; j++) {
		for (i = 0; i < ny; i++) {
			for (k = 0; k < nz; k++) {
				phiVin = phiVout = phiHout = phiHin = phiFin = phiFout = 0.0;
				for (m = 0; m < M; m++) {
					phiVin += w(m) * psiV(m, i, j, k, g);
					phiVout += w(m) * psiV(m, i, j + 1, k, g);
					phiHin += w(m) * psiH(m, i, j, k, g);
					phiHout += w(m) * psiH(m, i + 1, j, k, g);
					phiFin += w(m) * psiF(m, i, j, k, g);
					phiFout += w(m) * psiF(m, i, j, k + 1, g);
				}
				phi3V(j, i, k, g) = 0.125 * phiVin;
				phi3V(j + 1, i, k, g) = 0.125 * phiVout;
				phi3H(j, i, k, g) = 0.125 * phiHin;
				phi3H(j, i + 1, k, g) = 0.125 * phiHout;
				phi3F(j, i, k, g) = 0.125 * phiFin;
				phi3F(j, i + 1, k, g) = 0.125 * phiFout;
			}
		}
	}
}

void Simulacao3D() //TODO Incompleto
{
	int iteracoes = 0;
	while (iteracoes <= config.maxIterations)
	{
		printf("Iteracao: %d\n", ++iteracoes);

		for (int g = 0; g < config.NumGrupos; g++)
		{
			//calcula o fluxo angular de espalhamento (termo Psi_s da equação de transporte)
			Scatter3DIso(g); //OBS: implementar o Aniso

			Sweep3D(g, 0);	//fluxo no sentido do quadrante 1
			Sweep3D(g, 1);	//fluxo no sentido do quadrante 2
			Sweep3D(g, 2);	//fluxo no sentido do quadrante 3
			Sweep3D(g, 3);	//fluxo no sentido do quadrante 4

			//calcula o fluxo escalar "phi" a partir dos fluxos angulares "psi"
			//CalcScalarFluxFaces2D(g); //[OBS] implementar o 3D
		}
		//if (EstadoEstacionario())
		//	break;
		//Atualiza a solução do passo iterativo "n"
		//Update();
	}

	printf("Transporte: Total de Iteracoes: %d\n", iteracoes);

	//CalcScalarFluxCells2D();
}

void Sweep3D(int g, int q)
{
	//pra funcionar precisa alocar o psi, psiH, psiV, psiF, sExt, ksi como 3D
	int M = config.quadratura.direcoes;
	int fx = (q == 0 || q == 3 || q == 4 || q == 7) ? 0 : 1;
	int fy = (q == 0 || q == 1 || q == 4 || q == 5) ? 0 : 1;
	int fz = (q == 0 || q == 1 || q == 2 || q == 3) ? 0 : 1;
	double hx = config.MalhaHx, hy = config.MalhaHy, hz = config.MalhaHz;
	double dx = 2 / hx, dy = 2 / hy, dz = 2 / hz;
	int xbeg = fx * (nx - 1), xend = (1 - fx) * (nx - 1), xinc = 1 - 2 * fx;
	int ybeg = fy * (ny - 1), yend = (1 - fy) * (ny - 1), yinc = 1 - 2 * fy;
	int zbeg = fz * (nz - 1), zend = (1 - fz) * (nz - 1), zinc = 1 - 2 * fz;

	for (int k = zbeg; k != zend + zinc; k += zinc) {
		for (int j = xbeg; j != xend + xinc; j += xinc) {
			for (int i = ybeg; i != yend + yinc; i += yinc) {
				int zona = MicroZonas3D(i, j, k) - 1;
				double sigT = SigT(zona, g);
				int iOut = j + 1 - fx, iIn = j + fx;
				int jIn = i + fy, jOut = i + 1 - fy;
				int kIn = k + fz, kOut = k + 1 - fz;

				for (int m = 0; m < M; m++) { //para cada direção m do quadrante q
					double& psi_C = psi(m, i, j, k, g);	//fluxo angular central
					double& psiVout = psiV(m, i, iOut, k, g);	//fluxo angular emergente X
					double& psiVin = psiV(m, i, iIn, k, g);	//fluxo angular incidente X
					double& psiHout = psiH(m, jOut, j, k, g);	//fluxo angular emergente Y
					double& psiHin = psiH(m, jIn, j, k, g);	//fluxo angular incidente Y
					double& psiFout = psiF(m, i, j, kOut, g);	//fluxo angular emergente Z
					double& psiFin = psiF(m, i, j, kIn, g);	//fluxo angular incidente Z
					double  psiExt = 0; // sExt(m, j, i, k, g);    //fluxo angular externo
					double ex = mu(m) * dx, ey = eta(m) * dy, ez = ksi(m) * dz;

					//calculo do fluxo central, e dos fluxos emergentes nas faces
					double psiC = (ex * psiVin + ey * psiHin + ez * psiFin + psi_C + psiExt) / (ex + ey + ez + sigT);
					psiVout = 2 * psiC - psiVin;
					psiHout = 2 * psiC - psiHin;
					psiFout = 2 * psiC - psiFin;
				}
			}
		}
	}
}

void Scatter3DIso(int g)
{
	//pra funcionar precisa alocar o psi, psiH, psiV, psiF, sExt, ksi como 3D
	double L[1];
	double Ci[1];
	double *ci = scatterCi.arr;
	double *ce = scatterCe.arr;
	int M = config.quadratura.direcoes * 8;
	int G = config.NumGrupos;

	//cálculo do termo de espalhamento (Psi_s) da equação de transporte
	for (int k = 0; k < nz; k++) {
		for (int j = 0; j < nx; j++) {
			for (int i = 0; i < ny; i++) {
				int z = MicroZonas3D(i, j, k) - 1;
				L[0] = 0;
				#pragma region Cálculo dos termos Ci e L
				for (int gl = 0; gl <= g; gl++) { //para cada outro grupo g'
					Ci[0] = 0;
					for (int d = 0; d < M; d++) {
						//fluxo angular centrado = média dos fluxos nas faces
						double psi_C = 0.5*(psiH(d, i, j, k, gl) + psiH(d, i+1, j, k, gl));
						Ci[0] += w[0] * psi_C;
					}
					L[0] += SigS0(z, g, gl) * Ci[0];
				}
				#pragma endregion
				#pragma region Cálculos dos fluxos espalhados a partir dos fluxos incidentes
				for(int d = 0; d < M; d++) {
					double scatter = 0.0;
					scatter = 0.25*L[0]; //espalhamento isotrópico
					psi(d, i, j, k, g) = scatter;
				}
				#pragma endregion
			}
		}
	}
}
