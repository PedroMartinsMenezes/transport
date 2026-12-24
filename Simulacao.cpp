#include "stdafx.h"
#include <stdlib.h>
#include <stdio.h>
#include <locale.h>
#include <algorithm>
#include <string>
#include <sstream>
#include <fstream>
#include <iostream>
#include <string>
#include <cmath>
#include <thread>
#include <direct.h>
#include "Dimension.h"
#include "Config.h"
#include "Simulacao.h"
#include "Simulacao3D.h"
#include "UnitTest.h"
#include "DataAccess.h"
#include "ConfigReader.h"
#include "FileWriter.h"
//#include <tbb/task_group.h>
//#include <tbb/tick_count.h>
#pragma warning (disable : 4482)
using namespace std;

#pragma region Variáveis de Fluxo Negativo
int negative_counter_psiS = 0;		//esperado: sempre 0
int negative_counter_psiExt = 0;	//esperado: sempre 0
int negative_counter_psiC = 0;		//esperado: sempre 0
int negative_counter_psiVin = 0;	//esperado: sempre 0
int negative_counter_psiVout = 0;	//esperado: sempre 0
int negative_counter_psiHin = 0;	//esperado: sempre 0
int negative_counter_psiHout = 0;	//esperado: sempre 0
#pragma endregion

#pragma region Variáveis

//ifstream streamDados;	//dados30.dat
ifstream readStream2;

//Arquivo de configuração principal
std::string configPrincipal = "Entrada/config.txt";
std::string cenario = "";
std::string outDir = "Saida/" + cenario + "/";
std::vector<double> residuos;

//Matrizes
int nnx;						//Número total de faces verticais
int nny;						//Número total de faces horizontais
int nnz;						//Número total de faces frontais
int nx;							//Número total de nós X
int ny;							//Número total de nós Y
int nz;							//Número total de nós Z

double minHx, minHy;

Dimension1<double> mu;			//Componentes X das ordenadas (Mu)
Dimension1<double> eta;			//Componentes Y das ordenadas (Eta)
Dimension1<double> ksi;			//Componentes Z das ordenadas (Ksi)
Dimension1<double> w;			//Pesos das ordenadas discretas (omega)
Dimension1<int> sinalX;			//Sinal X dos Quadrantes 1/2/3/4 = 1/-1/-1/1
Dimension1<int> sinalY;			//Sinal Y dos Quadrantes 1/2/3/4 = 1/1/-1/-1

//Dimension2<int> MacroZonas;		//Zonas materiais (0: Vácuo, 1: Sadio, 2: Tumor) da malha grossa. Usado pra criar o MicroZonas.
Dimension2<char> Material;		//Zonas materiais (0: Vácuo, 1: Sadio, 2: Tumor) da malha fina.
Dimension3<int> MicroZonas3D;	//Zonas materiais (0: Vácuo, 1: Sadio, 2: Tumor) da malha fina.
Dimension2<double> SigT;		//Seção de Choque Total (Total Cross Section: Sigma_t) do material e grupo de energia.
Dimension2<double> SigA;		//Seção de Choque de Absorção (Absortion Cross Section: Sigma_a) do material e grupo de energia.

Dimension3<double> SigS0;		//Momento 0 da Seção de Choque de Espalhamento (Scattering Cross Section: Sigma_s)
Dimension3<double> SigS1;		//Momento 1 da Seção de Choque de Espalhamento (Scattering Cross Section: Sigma_s)
Dimension3<double> SigS2;		//Momento 2 da Seção de Choque de Espalhamento (Scattering Cross Section: Sigma_s)
Dimension3<double> SigS3;		//Momento 3 da Seção de Choque de Espalhamento (Scattering Cross Section: Sigma_s)

Dimension4<double> phi3V;		//Fluxo escalar nas faces verticais dos nós (Phi X)
Dimension4<double> phi3Vold;	//Fluxo escalar nas faces verticais dos nós (iteração anterior) (Phi X)
Dimension4<double> phi3H;		//Fluxo escalar nas faces horizontais dos nós (Phi Y)
Dimension4<double> phi3Hold;	//Fluxo escalar nas faces horizontais dos nós (iteração anterior) (Phi Y)
Dimension4<double> phi3F;		//Fluxo escalar nas faces horizontais dos nós (Phi Z)
Dimension4<double> phi3Fold;	//Fluxo escalar nas faces horizontais dos nós (iteração anterior) (Phi Z)

Dimension5<double> sExt;		//Fluxos Angulares Externos (Psi ext)
Dimension5<double> psiV;		//Fluxos Angulares nas faces verticais (Psi X)
Dimension5<double> psiH;		//Fluxos Angulares nas faces horizontais (Psi Y)
Dimension5<double> psiF;		//Fluxos Angulares nas faces frontais (Psi Z)
Dimension5<double> psi;			//Fluxos Angulares nos centros dos nós (Psi)
Dimension5<double> psiG;		//Fluxos Angulares nos centros dos nós (Psi) de outrus grupos

Dimension4<double> psiVIn;		//Fluxos Angulares nas faces verticais (Psi X) do contorno
Dimension4<double> psiHIn;		//Fluxos Angulares nas faces horizontais (Psi Y) do contorno

Dimension3<double> phi;			//Fluxo escalar nos centros dos nós (Phi)
Dimension3<double> phiOld;		//Fluxo escalar nos centros dos nós (Phi)
Dimension3<double> dose;		//Dose de radiação
Dimension2<double> massa;		//População de células tumorias

Dimension1<double> scatterCi;	//Coeficientes internos da expansão dos polinômios de Legendre
Dimension1<double> scatterCe;	//Coeficientes externos da expansão dos polinômios de Legendre

//Configurações de geração da saída -------------------------------------------
bool SalvarFluxoExterno = false;
bool SalvarFluxoMedio = false;
bool SalvarFluxoAngularCentral = false;
bool SalvarFluxoAngularVert = false;
bool SalvarFluxoAngularHoriz = false;
bool SalvarFluxoMedioTecPlot = false;
bool SalvarFluxoMedioBMP = false;
bool SalvarFluxoMedioVTK = false;

//Configuração da simulação ===================================================
Config config;

#pragma endregion

#ifdef debug_fluxo_negativo_Sweep2D_in
#undef debug_fluxo_negativo_Sweep2D_in
#define debug_fluxo_negativo_Sweep2D_in()\
if (psiVin < 0 || psiHin < 0 || psiExt < 0 || ex < 0 || ey < 0 || sigT < 0) {\
	printf("Sweep2D [in] fluxo negativo. (i,j,m)=(%d,%d,%d) psiVin(%f) psiHin(%f) psiS(%f) psiExt(%f) ex(%f) ey(%f) sigT(%f)\n", i, j, m, psiVin, psiHin, psiS, psiExt, ex, ey, sigT);\
	if (psiVin < 0) negative_counter_psiVin++;\
	if (psiHin < 0) negative_counter_psiVin++;\
	if (psiS < 0) negative_counter_psiS++;\
	if (psiExt < 0) negative_counter_psiExt++;\
	system("pause");\
	exit(0);\
}
#else
#define debug_fluxo_negativo_Sweep2D_in()
#endif

#ifdef debug_fluxo_negativo_Sweep2D_out
#undef debug_fluxo_negativo_Sweep2D_out
#define debug_fluxo_negativo_Sweep2D_out()\
if (psiVout < 0 || psiHout < 0 || psiC < 0) {\
	if (psiVout < 0) negative_counter_psiVout++;\
	if (psiHout < 0) negative_counter_psiHout++;\
	if (psiC < 0) negative_counter_psiC++;\
	printf("Sweep2D [out] fluxo negativo. (i,j,m)=(%d,%d,%d) psiVout(%f) psiHout(%f) psiC(%f)\n", i, j, m, psiVout, psiHout, psiC);\
	printf("ex = %f; psiVin = %f; ey = %f; psiHin = %f; psiS = %f; psiExt = %f; sigT = %f; psiC = %f;\n", ex, psiVin, ey, psiHin, psiS, psiExt, sigT, psiC);\
	printf("hx(%f) hy(%f) 2*mu/SigT(%f)\n", hx, hy, 2*mu(m)/sigT);\
	printf("minHx(%f) minHy(%f)\n", minHx, minHy);\
	system("pause");\
	exit(1);\
}
#else
#define debug_fluxo_negativo_Sweep2D_out()
#endif

std::string return_current_time_and_date()
{
	auto now = std::chrono::system_clock::now();
	auto in_time_t = std::chrono::system_clock::to_time_t(now);

	std::stringstream ss;
	ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %X");
	return ss.str();
}

void SavePsiFaces(const char* msg)
{
	printf("%s\n", msg);
	printGroupOrdinateRowCol(psiV, outDir + "psiV");
	printGroupOrdinateRowCol(psiH, outDir + "psiH");
	system("pause");
}

void SaveResult(double minPhi, double maxPhi, double minDose, double maxDose, string negativoEncontrado, int iteracoes, float tempo)
{
	string pathResultado = outDir + "resultado.txt";
	FILE* resultado = fopen(pathResultado.c_str(), "w");

	if (resultado)
	{
		string anisotropia = config.OrdemEspalhamento == 0 ? "on" : "off";

		fprintf(resultado, "{\n");
		fprintf(resultado, "\t\"Cenario\": \"%s\",\n", cenario.c_str());
		fprintf(resultado, "\t\"Iteracoes\": %d,\n", iteracoes);
		fprintf(resultado, "\t\"Tempo\": %f,\n", tempo);
		fprintf(resultado, "\t\"Grade\": [%d,%d],\n", config.MalhaNx, config.MalhaNy);
		fprintf(resultado, "\t\"Grupos\": %d,\n", config.NumGrupos);
		fprintf(resultado, "\t\"Direcoes\": %d,\n", config.quadratura.ordenadas);
		fprintf(resultado, "\t\"Isotropico\": \"%s\",\n", anisotropia.c_str());
		fprintf(resultado, "\t\"Potencia\": %f,\n", config.PotenciaFonte);
		fprintf(resultado, "\t\"FluxoMin\": %f,\n", minPhi);
		fprintf(resultado, "\t\"FluxoMax\": %f,\n", maxPhi);
		fprintf(resultado, "\t\"DoseMin\": %f,\n", minDose);
		fprintf(resultado, "\t\"DoseMax\": %f,\n", maxDose);
		fprintf(resultado, "\t\"FluxoNegativo\": \"%s\"\n", negativoEncontrado.c_str());
		fprintf(resultado, "}");

		fclose(resultado);
	}
}

void SalvarResiduo()
{
	string path = outDir + "Residuo.csv";
	if (residuos.size() > 0)
	{
		FILE* file = fopen(path.c_str(), "w");
		if (file != 0)
		{
			for (int i = 0; i < residuos.size(); i++)
			{
				if (i - 1 < residuos.size())
					fprintf(file, "%.8f\t", residuos[i]);
				else
					fprintf(file, "%.8f", residuos[i]);
			}
			fclose(file);
		}
	}
}

void Start()
{
	//tbb::tick_count mainStartTime = tbb::tick_count::now();
	const clock_t begin_time = clock();
	#pragma region Entrada de Dados
	ConfigReader reader;
	try
	{
		//se o cenario não foi fornecido usamos o cenário padrão definido no Entrada/config.txt
		if (cenario.size() == 0)
		{
			reader.OpenDictionary("Entrada/config.txt");
			cenario = reader.readString("Cenario");
			reader.Close();
			configPrincipal = "Entrada/" + cenario + ".txt";
			outDir = "Saida/" + cenario + "/";
		}

		//lemos os parâmetros do cenário selecionado
		reader.OpenDictionary(configPrincipal);
	}
	catch (const exception& e)
	{
		cout << "Falha ao ler o arquivo '" << configPrincipal << "'. " << e.what() << endl;
		exit(1);
	}
	
	//Lê os parâmetros do config.txt
    ReadMainConfig(reader);

	//Lê os parâmetros do dados30.dat
	ReadDataConfig(reader);
	#pragma endregion

	int totalEscalares = config.quadratura.ordenadas * config.MalhaNx * config.MalhaNy * config.NumGrupos;
	int totalMB = ((8 * totalEscalares / (1024.0*1024.0)) + 0.5);
	int iteracoes;

	//Exibindo os parâmetros
	cout << return_current_time_and_date() << '\n';
	printf("Cenario: %s\n", cenario.c_str());
	printf("ParallelSweep : %d\n", config.ParallelSweep);
	printf("Quadratura Sn : S%d\n", config.OrdemQuadratura);
	printf("Anisotropia Pn : P%d\n", config.OrdemEspalhamento);
	printf("Tolerância : %f\n", config.tolerancia);
	printf("Domínio(w, h) : %f, %f\n", config.MalhaSx, config.MalhaSy);
	printf("Resolução(x, y) : %d, %d\n", config.MalhaNx, config.MalhaNy);
	printf("Direções(m) : %d\n", config.quadratura.ordenadas);
	printf("Grupos(g) : %d\n", config.NumGrupos);
	printf("Escalares requeridos: %d\n", totalEscalares);
	printf("Memória requerida(MB): %d\n", totalMB);
	printf("\n");

	Initialize();
	InicializaFonteFixa();
	InicializaMateriais();

	if (config.NumDimensoesEspaciais == 2)
	{
		iteracoes = Simulacao2D();
	}
	else if (config.NumDimensoesEspaciais == 3)
	{
		Simulacao3D();
	}

	float tempo = float(clock() - begin_time) / CLOCKS_PER_SEC;
	std::cout << "\nTempo total(s): " << tempo << std::endl;
	
	Saida(tempo, iteracoes);
}

//verifica se a condição de contorno está sendo respeitada
void CheckBoundaryConditions(int g, const char* msg)
{
	int i, j, m, fx, fy, q, xbeg, xend, ybeg, yend, xinc, yinc;
	int D = config.quadratura.direcoes;

	#pragma region checagem da linha inferior i = 0
	i = 0;
	for (int j = 0; j < nx; j++)
	{
		for (int m = 0; m < D; m++) {
			if (psiH(m, q=0, i, j, g) != 0 || psiH(m, q=1, i, j, g) != 0)
			{
				printf("%s\n", msg);
				printf("Fluxo incidente no contorno inferior: m=%3d,q=%3d,i=%3d,j=%3d,g=%3d\n", m, q, i, j, g);
				SavePsiFaces("CheckBoundaryConditions");
				exit(0);
			}
		}
	}
	#pragma endregion
	#pragma region checagem da linha superior i = ny
	i = ny;
	for (int j = 0; j < nx; j++)
	{
		for (int m = 0; m < D; m++) {
			if (psiH(m, q=2, i, j, g) != 0 || psiH(m, q=3, i, j, g) != 0)
			{
				printf("Fluxo incidente no contorno superior: m=%3d,q=%3d,i=%3d,j=%3d,g=%3d\n", m, q, i, j, g);
				SavePsiFaces("CheckBoundaryConditions");
				exit(0);
			}
		}
	}
	#pragma endregion
	#pragma region checagem da coluna esquerda i = 0
	j = 0;
	if (config.OrigemFluxoEsq == 1) {
		ybeg = (config.OrigemFluxoEsqInicio / config.MalhaSy)*config.MalhaNy;
		yend = (config.OrigemFluxoEsqFim / config.MalhaSy)*config.MalhaNy;
	}
	for (int i = 0; i < ny; i++)
	{
		if (i >= ybeg && i < yend)
			continue;
		for (int m = 0; m < D; m++) {
			if (psiV(m, q=0, i, j, g) != 0)
			{
				printf("%s. Fluxo: %14.10f\n", msg, psiV(m, q, i, j, g));
				printf("Fluxo incidente no contorno esquerdo: m=%3d,q=%3d,i=%3d,j=%3d,g=%3d\n", m, q, i, j, g);
				SavePsiFaces("Check Left");
				exit(0);
			}
			if (psiV(m, q=3, i, j, g) != 0)
			{
				printf("%s. Fluxo: %14.10f\n", msg, psiV(m, q, i, j, g));
				printf("Fluxo incidente no contorno esquerdo: m=%3d,q=%3d,i=%3d,j=%3d,g=%3d\n", m, q, i, j, g);
				SavePsiFaces("Check Left");
				exit(0);
			}
		}
	}
	#pragma endregion
	#pragma region checagem da coluna direita j = nx
	j = nx;
	for (int i = 0; i < ny; i++)
	{
		for (int m = 0; m < D; m++) {
			if (psiV(m, q=1, i, j, g) != 0)
			{
				printf("%s. Fluxo: %14.10f\n", msg, psiV(m, q, i, j, g));
				printf("Fluxo incidente no contorno direito: m=%3d,q=%3d,i=%3d,j=%3d,g=%3d\n", m, q, i, j, g);
				SavePsiFaces("Check Right");
				exit(0);
			}
			if (psiV(m, q=2, i, j, g) != 0)
			{
				printf("%s. Fluxo: %14.10f\n", msg, psiV(m, q, i, j, g));
				printf("Fluxo incidente no contorno direito: m=%3d,q=%3d,i=%3d,j=%3d,g=%3d\n", m, q, i, j, g);
				SavePsiFaces("Check Right");
				exit(0);
			}
		}
	}
	#pragma endregion
}

//espalhamento de psi's de outros grupos g' para o grupo g
//Com Erro
void ScatterExt2D()
{
	double L[30*13] = {0}; //Parcelas a expansão dos polinômios de legendre
	double Ci[10] = {0};
	double *ci = scatterCi.arr;
	double *ce = scatterCe.arr;
	int M = config.quadratura.ordenadas;
	int G = config.NumGrupos;
	psiG.Set(0);
	memset(L, 0, sizeof(L));

	for (int gl = 0; gl < G; gl++) { //para cada grupo g' doador
		for (int g = gl; g < G; g++) { //para cada outro grupo g recebedor
			for (int j = 0; j < nx; j++) { //para cada coluna j
				for (int i = 0; i < ny; i++) { //para cada linha i
					memset(L, 0, sizeof(L));
					int z = Material(i, j) - 1;
					#pragma region Cálculo das somas dos coeficientes interno e externo
					memset(Ci, 0, sizeof(Ci));
				
					for (int n = 0; n < M; n++) { //para cada outra direção Omega'
						//fluxo angular centrado = média dos fluxos nas faces
						double psi_C = 0.5 * (psiV(n, 0, i, j, gl) + psiV(n, 0, i, j + 1, gl));

						//soma dos coeficientes internos (dentro dos somatórios)
						for (int p = 0; p < 10; p++) 
							Ci[p] += ci[p * M + n] * psi_C;
					}
				
					L[13*g+0] += SigS0(z, g, gl) * Ci[0];	//Ordem 0

					L[13*g+1] += SigS1(z, g, gl) * Ci[1];	//Ordem 1
					L[13*g+2] += SigS1(z, g, gl) * Ci[2];	//Ordem 1

					L[13*g+3] += SigS2(z, g, gl) * Ci[0];	//Ordem 2
					L[13*g+4] += SigS2(z, g, gl) * Ci[3];	//Ordem 2
					L[13*g+5] += SigS2(z, g, gl) * Ci[4];	//Ordem 2
					L[13*g+6] += SigS2(z, g, gl) * Ci[5];	//Ordem 2

					L[13*g+7] += SigS3(z, g, gl) * Ci[1];	//Ordem 3
					L[13*g+8] += SigS3(z, g, gl) * Ci[2];	//Ordem 3
					L[13*g+9] += SigS3(z, g, gl) * Ci[6];	//Ordem 3
					L[13*g+10]+= SigS3(z, g, gl) * Ci[7];	//Ordem 3
					L[13*g+11]+= SigS3(z, g, gl) * Ci[8];	//Ordem 3
					L[13*g+12]+= SigS3(z, g, gl) * Ci[9];	//Ordem 3

					#pragma region Cálculos dos fluxos espalhados a partir dos fluxos incidentes
					for (int m = 0; m < M; m++) {
						#pragma region espalhamento isotrópico (SigS0)
						double scatter0 = 0.25*L[13*g+0];
						#pragma endregion
						#pragma region espalhamento anisotrópico (SigS1, SigS2, SigS3)
						double scatter1 = ce[1*M+m]*L[13*g+1] +ce[2*M+m]*L[13*g+2];
						double scatter2 = ce[3*M+m]*L[13*g+3] +ce[4*M+m]*L[13*g+4] +ce[5*M+m]*L[13*g+5] +ce[6*M+m]*L[13*g+6];
						double scatter3 = ce[7*M+m]*L[13*g+7] +ce[8*M+m]*L[13*g+8] +ce[9*M+m]*L[13*g+9] +ce[10*M+m]*L[13*g+10] +ce[11*M+m]*L[13*g+11] +ce[12*M+m]*L[12];
						#pragma endregion
						psiG(m, 0, i, j, g) += scatter0 + scatter1 + scatter2 + scatter3;
					}
					#pragma endregion
				}
				#pragma endregion
			}
		}
	}
}

int Simulacao2D()
{
	InitScatter2D();
	int iteracoes = 1;
	residuos.clear();

	//loop temporal
	while (iteracoes <= config.maxIterations)
	{
		printf("Iteracao: %d\n", iteracoes);
		phi.Set(0);

		//loops dos grupos de energia
		for (int g = 0; g < config.NumGrupos; g++)
		{
			//calcula o fluxo angular de espalhamento (termo Psi_s da equação de transporte)
			if (config.OrdemEspalhamento == 0)
				Scatter2DIso(g);
			else
				Scatter2D(g);

			Sweep2D(g, 0);	//fluxo no sentido do quadrante 1
			//CheckBoundaryConditions(g, "Sweep2D Q1");

			Sweep2D(g, 1);	//fluxo no sentido do quadrante 2
			//CheckBoundaryConditions(g, "Sweep2D Q2");

			Sweep2D(g, 2);	//fluxo no sentido do quadrante 3
			//CheckBoundaryConditions(g, "Sweep2D Q3");

			Sweep2D(g, 3);	//fluxo no sentido do quadrante 4
			//CheckBoundaryConditions(g, "Sweep2D Q4");
		}

		bool estacionario = EstadoEstacionario();

		if (config.iterations != 0 && config.iterations == iteracoes)
			break;
		if (config.iterations == 0 && estacionario)
			break;
		//Atualiza a solução do passo iterativo "n"
		Update();
		if (iteracoes < config.maxIterations)
			iteracoes++;
	}

	printf("\nTransporte: Total de Iteracoes: %d\n", iteracoes);

	CalcScalarFluxCells2D();

	if (config.CalcularDose)
		CalcDoseRadicao();

	if (config.CalcularCrescimento)
		CalcCrescimento();

	return iteracoes;
}

//não utilizado
int Simulacao2DExperimental()
{
	InitScatter2D();
	int iteracoes = 0;

	//loop temporal
	while (iteracoes <= config.maxIterations)
	{
		printf("Iteracao: %d\n", ++iteracoes);
		phi.Set(0);

		//loops dos grupos de energia
		for (int g = 0; g < config.NumGrupos; g++)
		{
			//faz o espalhamento
			Scatter2D(g);
			
			//faz o transporte (paralelo)
			thread varreduraQuadrante1(Sweep2D, g, 0);
			thread varreduraQuadrante2(Sweep2D, g, 1);
			thread varreduraQuadrante3(Sweep2D, g, 2);
			thread varreduraQuadrante4(Sweep2D, g, 3);

			varreduraQuadrante1.join();
			varreduraQuadrante2.join();
			varreduraQuadrante3.join();
			varreduraQuadrante4.join();
			
			//CheckBoundaryConditions(g, "Grupo");
		}
		
		if (EstadoEstacionario())
			break;
		//Atualiza a solução do passo iterativo "n"
		Update();
	}

	printf("\nTransporte: Total de Iteracoes: %d\n", iteracoes);

	CalcScalarFluxCells2D();

	if (config.CalcularDose)
		CalcDoseRadicao();

	if (config.CalcularCrescimento)
		CalcCrescimento();

	return iteracoes;
}

//Lê a configuração principal
void ReadMainConfig(ConfigReader& reader)
{
	//Lê o número de dimensões do problema (1 ou 2)
	config.NumDimensoesEspaciais = reader.readInt("NumDimensoesEspaciais");

    //ordem da quadratura angular
	config.OrdemQuadratura = reader.readInt("OrdemQuadratura");
	config.quadratura = QuadratureSn(config.OrdemQuadratura);
	config.RodarPython = reader.readString("RodarPython");
	config.ModoFortran = reader.readInt("ModoFortran");

	if (config.OrdemQuadratura < 0) {
		config.ArquivoQuadratura = "";
	}
	else if (config.OrdemQuadratura == 4) {
		config.ArquivoQuadratura = "entrada/Lq04.dat";
	}
	else if (config.OrdemQuadratura == 6) {
		config.ArquivoQuadratura = "entrada/Lq06.dat";
	}
	else if (config.OrdemQuadratura == 8) {
		config.ArquivoQuadratura = "entrada/Lq08.dat";
	}
	else if (config.OrdemQuadratura == 16) {
		config.ArquivoQuadratura = "entrada/Lq16.dat";
	}
	else {
		cout << "OrdemQuadratura inválida. Valores válidos: 4,6,8 ou valores negativos. Informou " << config.OrdemQuadratura << endl;
		exit(1);
	}

	//ordem do espalhamento (L = 3) para o cálculos dos termos q0, q1, q2, q3
	config.OrdemEspalhamento = reader.readInt("OrdemEspalhamento");

	//lê o número de grupos de energia
	config.NumGrupos = reader.readInt("NumGrupos");

	config.TipoEspalhamento = (TipoEspalhamento)reader.readInt("TipoEspalhamento");

	//lê o número de materiais do domínio (2: Sadio, Doente)
	config.NumMateriais = reader.readInt("NumMateriais");

	config.GeometriaTumor = (TipoGeometriaTumor)reader.readInt("GeometriaTumor");
	config.GeometriaDominio = (TipoGeometriaDominio)reader.readInt("GeometriaDominio");

	//tolerância da convergência da solução
	config.tolerancia = reader.readDouble("Tolerancia");

	config.SigmaA = reader.readString("Sigma_A");

	config.Tecido1_SigmaT  = reader.readString("Tecido1_SigmaT");
	config.Tecido1_SigmaS0 = reader.readString("Tecido1_SigmaS0");
	config.Tecido1_SigmaS1 = reader.readString("Tecido1_SigmaS1");
	config.Tecido1_SigmaS2 = reader.readString("Tecido1_SigmaS2");
	config.Tecido1_SigmaS3 = reader.readString("Tecido1_SigmaS3");

	config.Tecido2_SigmaT  = reader.readString("Tecido2_SigmaT");
	config.Tecido2_SigmaS0 = reader.readString("Tecido2_SigmaS0");
	config.Tecido2_SigmaS1 = reader.readString("Tecido2_SigmaS1");
	config.Tecido2_SigmaS2 = reader.readString("Tecido2_SigmaS2");
	config.Tecido2_SigmaS3 = reader.readString("Tecido2_SigmaS3");

	//iteracoes internas: (0) controle em fluxo. (1..n) numero fixo de internas
	config.maxIterations = reader.readInt("IteracoesInternas");
	config.iterations = reader.readInt("Iteracoes");

	//Posições espessura da fonte fixa
	config.OrigemFluxoEsq = reader.readInt("OrigemFluxoEsq");
	config.OrigemFluxoEsqInicio = reader.readDouble("OrigemFluxoEsqInicio");
	config.OrigemFluxoEsqFim = reader.readDouble("OrigemFluxoEsqFim");

	config.OrigemFluxoInf = reader.readInt("OrigemFluxoInf");
	config.OrigemFluxoInfInicio = reader.readDouble("OrigemFluxoInfInicio");
	config.OrigemFluxoInfFim = reader.readDouble("OrigemFluxoInfFim");

	config.OrigemFluxoDir = reader.readInt("OrigemFluxoDir");
	config.OrigemFluxoDirInicio = reader.readDouble("OrigemFluxoDirInicio");
	config.OrigemFluxoDirFim = reader.readDouble("OrigemFluxoDirFim");

	config.OrigemFluxoSup = reader.readInt("OrigemFluxoSup");
	config.OrigemFluxoSupInicio = reader.readDouble("OrigemFluxoSupInicio");
	config.OrigemFluxoSupFim = reader.readDouble("OrigemFluxoSupFim");

	//Potência da fonte fixa
	config.PotenciaFonte = reader.readDouble("PotenciaFonte");

	//Dados da malha
	config.MalhaNx = reader.readInt("MalhaNx");
	config.MalhaNy = reader.readInt("MalhaNy");
	config.MalhaNz = reader.readInt("MalhaNz");
	config.MalhaSx = reader.readDouble("MalhaSx");
	config.MalhaSy = reader.readDouble("MalhaSy");
	config.MalhaSz = reader.readDouble("MalhaSz");
	config.MalhaHx = config.MalhaSx / config.MalhaNx;
	config.MalhaHy = config.MalhaSy / config.MalhaNy;
	config.MalhaHz = config.MalhaSz / config.MalhaNz;
	config.TumorX = reader.readDouble("TumorX");
	config.TumorY = reader.readDouble("TumorY");
	config.TumorZ = reader.readDouble("TumorZ");
	config.TumorSx = reader.readDouble("TumorSx");
	config.TumorSy = reader.readDouble("TumorSy");
	config.TumorSz = reader.readDouble("TumorSz");
	config.ParallelSweep = reader.readInt("ParallelSweep");
	config.OptimizeMemory = reader.readInt("OptimizeMemory");
	config.CalcularDose = reader.readInt("CalcularDose");
	config.CalcularCrescimento = reader.readInt("CalcularCrescimento");

	//lendo configurações de saída
	SalvarFluxoExterno = reader.readInt("SalvarFluxoExterno") == 1;
	SalvarFluxoMedio = reader.readInt("SalvarFluxoMedio") == 1;
	SalvarFluxoAngularCentral = reader.readInt("SalvarFluxoAngularCentral") == 1;
	SalvarFluxoAngularVert = reader.readInt("SalvarFluxoAngularVert") == 1;
	SalvarFluxoAngularHoriz = reader.readInt("SalvarFluxoAngularHoriz") == 1;
	SalvarFluxoMedioTecPlot = reader.readInt("SalvarFluxoMedioTecPlot") == 1;
	SalvarFluxoMedioBMP = reader.readInt("SalvarFluxoMedioBMP") == 1;
	SalvarFluxoMedioVTK = reader.readInt("SalvarFluxoMedioVTK") == 1;

	//preenche as variáveis
	nx = config.MalhaNx;
	ny = config.MalhaNy;
	nnx = nx + 1;
	nny = ny + 1;
}

void InicializaSecoesChoque()
{
	int G = config.NumGrupos;
	int nz = config.NumMateriais;
	int M = config.quadratura.direcoes;
	
	//seções de choque
	SigA.Resize(nz, G);
	SigT.Resize(nz, G);
	SigS0.Resize(nz, G, G);
	SigS1.Resize(nz, G, G);
	SigS2.Resize(nz, G, G);
	SigS3.Resize(nz, G, G);

	#pragma region Leitura das seções de choque
	//Lê a seção de choque de absorção (SigmaA)
	ReadDim1(config.SigmaA.c_str(), SigA, 1, 0, G - 1);

	//Lê a seção de choque total (SigmaT)
	ReadDim1(config.Tecido1_SigmaT.c_str(), SigT, 0, 0, G - 1);
	ReadDim1(config.Tecido2_SigmaT.c_str(), SigT, 1, 0, G - 1);	

	//Lê a seção de choque de espalhamento isotrópico (SigmaS0)
	ReadDim3(config.Tecido1_SigmaS0.c_str(), SigS0, 0, 0, G - 1, 0, G - 1);
	ReadDim3(config.Tecido2_SigmaS0.c_str(), SigS0, 1, 0, G - 1, 0, G - 1);
	
	//Lê a componente 1 da seção de choque de espalhamento anisotrópico (SigmaS1)
	if (config.OrdemEspalhamento >= 1) {
		ReadDim3(config.Tecido1_SigmaS1.c_str(), SigS1, 0, 0, G - 1, 0, G - 1);
		ReadDim3(config.Tecido2_SigmaS1.c_str(), SigS1, 1, 0, G - 1, 0, G - 1);
	}
	//Lê a componente 2 da seção de choque de espalhamento anisotrópico (SigmaS2)
	if (config.OrdemEspalhamento >= 2) {
		ReadDim3(config.Tecido1_SigmaS2.c_str(), SigS2, 0, 0, G - 1, 0, G - 1);
		ReadDim3(config.Tecido2_SigmaS2.c_str(), SigS2, 1, 0, G - 1, 0, G - 1);
	}
	//Lê a componente 3 da seção de choque de espalhamento anisotrópico (SigmaS3)
	if (config.OrdemEspalhamento >= 3) {
		ReadDim3(config.Tecido1_SigmaS3.c_str(), SigS3, 0, 0, G - 1, 0, G - 1);
		ReadDim3(config.Tecido2_SigmaS3.c_str(), SigS3, 1, 0, G - 1, 0, G - 1);
	}
	#pragma endregion
}

void InicializaDirecoes()
{
	//abre o arquivo da quadratura angular com os valores de: mu, eta, omega
	//onde:
	//mu	Componente x da ordenada discreta
	//eta	Componente y da ordenada discreta
	//w		Peso da ordenada discreate na quadratura
	if (config.ArquivoQuadratura.size() > 0)
	{
		readStream2.open(config.ArquivoQuadratura);
		if (!readStream2.is_open())
		{
			cout << "Falha ao abrir o arquivo '" << config.ArquivoQuadratura << "'" << endl;
			exit(1);
		}
	}

	//aloca as ordenadas discretas e pesos da quadratura
	mu.Resize(config.quadratura.ordenadas);
	eta.Resize(config.quadratura.ordenadas);
	w.Resize(config.quadratura.ordenadas);

	//preenche os valores das direções
	int M = config.quadratura.direcoes;
	if (config.ArquivoQuadratura.size() > 0)
	{
		//le do arquivo caso use a quadratura do livro Lewis.Miller
		for (int m = 0; m < M; m++) {
			mu(m) = readDouble(readStream2);
			eta(m) = readDouble(readStream2);
			w(m) = readDouble(readStream2);
		}
	}
	else
	{
		//preenche as direções do primeiro quadrante uniformemente
		double deltaTheta = (3.14159265358979323846 / 2) / M;
		double theta0 = deltaTheta / 2;
		for (int m = 0; m < M; m++) {
			double ang = theta0 + m * deltaTheta;
			mu(m) = cos(ang);
			eta(m) = sin(ang);
			w(m) = 1.0 / M;
		}
	}

	//fecha o arquivo da quadratura angular
	if (readStream2.is_open())
		readStream2.close();
}

void ReadDataConfig(ConfigReader& reader)
{
	InicializaSecoesChoque();

	InicializaDirecoes();
}

//inicializa os arrays dos fluxos de fontes
void Initialize()
{
	int M = config.quadratura.direcoes;
	int G = config.NumGrupos;
	
	//fluxos angulares central, externo e nas faces verticais e horizontais
	psi.Resize(M, 4, ny, nx, G);
	//psiG.Resize(M, 4, ny, nx, G); //Usado pelo ScatterExt2D
	sExt.Resize(M, 4, ny, nx, G);
	psiV.Resize(M, 4, ny, nnx, G);
	psiH.Resize(M, 4, nny, nx, G);
	//usado no MemoryOptimized
	//psiVIn.Resize(M, 4, ny, G);
	//psiHIn.Resize(M, 4, nx, G);
	//

	//fluxos escalares nos centros
	phi.Resize(ny, nx, G); //colunas, linhas, grupos
	phiOld.Resize(ny, nx, G); //colunas, linhas, grupos
	dose.Resize(ny, nx, G);
	massa.Resize(ny, nx);

	//sentidos de varredura
	sinalX.Resize(4);
	sinalY.Resize(4);
	sinalX(0) = 1;	sinalY(0) = 1;
	sinalX(1) = -1;	sinalY(1) = 1;
	sinalX(2) = -1;	sinalY(2) = -1;
	sinalX(3) = 1;	sinalY(3) = -1;

	//preenchendo as ordenadas para cada quadrante
	for (int q = 0; q < 4; q++) {
		double sx = (double)(sinalX(q));
		double sy = (double)(sinalY(q));
		for (int m = 0; m < config.quadratura.direcoes; m++) {
			int d = q * config.quadratura.direcoes + m;
			mu(d) = sx * mu(m);
			eta(d) = sy * eta(m);
			w(d) = w(m);
		}
	}

	//print(mu, "mu");
	//print(eta, "eta");
	//print(w, "omega");

	//Cria o direório caso não exista
	_mkdir("Saida");
	_mkdir(outDir.c_str());
}

#pragma region Cálculos 2D
void InitScatter2D()
{
	//Pré-Cálculo dos coeficientes do termo de espalhamento
	int M = config.quadratura.direcoes;
	int D = config.quadratura.ordenadas;
	scatterCi.Resize(13 * 4 * M);
	scatterCe.Resize(13 * 4 * M);
	double* ci = scatterCi.arr;
	double* ce = scatterCe.arr;

	for (int d = 0; d < D; d++) {
		const double mu2 = mu(d)*mu(d), eta2 = eta(d)*eta(d);
		const double muEta2 = mu(d)*eta2, etaMu2 = eta(d)*mu2;
		const double mu3 = mu(d)*mu(d)*mu(d), eta3 = eta(d)*eta(d)*eta(d);
		#pragma region Coeficientes internos (dentro dos somatórios)
		ci[0*4*M + d] = w(d);						//Ordem 0 (sum0)
		
		ci[1*4*M + d] = mu(d) * w(d);				//Ordem 1 (sum1)
		ci[2*4*M + d] = eta(d) * w(d);				//Ordem 1 (sum2)
		
		ci[3*4*M + d] = w(d);						//Ordem 2 (sum0)
		ci[4*4*M + d] = mu(d) * eta(d) * w(d);		//Ordem 2 (sum3)
		ci[5*4*M + d] = mu2 * w(d);                 //Ordem 2 (sum4)
		ci[6*4*M + d] = eta2 * w(d);                //Ordem 2 (sum5)
		
		ci[7*4*M + d] = mu(d) * w(d);				//Ordem 3 (sum1)
		ci[8*4*M + d] = eta(d) * w(d);				//Ordem 3 (sum2)
		ci[9*4*M + d] = mu2 * eta(d) * w(d);		//Ordem 3 (sum6)
		ci[10*4*M + d] = mu(d) * eta2 * w(d);       //Ordem 3 (sum7)
		ci[11*4*M + d] = mu3 * w(d);                //Ordem 3 (sum8)
		ci[12*4*M + d] = eta3 * w(d);               //Ordem 3 (sum9)
		#pragma endregion
		#pragma region Coeficientes externos (fora dos somatórios)
		ce[0*4*M + d] = 0.25;											//Ordem 0

		ce[1*4*M + d] = 0.75 * mu(d);									//Ordem 1
		ce[2*4*M + d] = 0.75 * eta(d);									//Ordem 1

		ce[3*4*M + d] = 1.25 -1.875*mu2 -1.875*eta2;					//Ordem 2
		ce[4*4*M + d] = 3.75 * mu(d) * eta(d);							//Ordem 2
		ce[5*4*M + d] = 3.75*mu2 + 1.875*eta2 - 1.875;					//Ordem 2
		ce[6*4*M + d] = 3.75*eta2 + 1.875*mu2 - 1.875;					//Ordem 2

		ce[7*4*M + d] = 10.5 * mu(d) - 13.125*mu3 - 13.125*muEta2;		//Ordem 3
		ce[8*4*M + d] = 10.5 * eta(d) - 13.125*eta3 - 13.125*etaMu2;	//Ordem 3
		ce[9*4*M + d] = 13.125 * eta3 + 26.25*etaMu2 - 13.125*eta(d);	//Ordem 3
		ce[10*4*M +d] = 13.125 * mu3 + 26.25*muEta2 - 13.125*mu(d);		//Ordem 3
		ce[11*4*M +d] = 17.5*mu3 + 13.125*muEta2 - 13.125*mu(d);		//Ordem 3
		ce[12*4*M +d] = 17.5*eta3 + 13.125*etaMu2 - 13.125*eta(d);		//Ordem 3
		#pragma endregion
	}

	#pragma region verificando fluxo negativo para ci e ce
	#ifdef debug_fluxo_negativo
	//print(scatterCi, "scatterCi");
	//print(scatterCe, "scatterCe");
	#endif
	#pragma endregion
}

//Cálculo da fonte anisotrópica de espalhamento pra cada ponto em todas as direções
void Scatter2D(int g)
{
	double L[13]; //Parcelas a expansão dos polinômios de legendre
	double Ci[13];
	double *ci = scatterCi.arr;
	double *ce = scatterCe.arr;
	int M = config.quadratura.ordenadas;
	int G = config.NumGrupos;

	//cálculo do termo de espalhamento (Psi_s) da equação de transporte
	for (int j = 0; j < nx; j++) { //para cada coluna i
		for (int i = 0; i < ny; i++) { //para cada linha j
			int z = Material(i, j) - 1;
			memset(L, 0, sizeof(L));
			#pragma region Cálculo das somas dos coeficientes interno e externo
			for (int gl = 0; gl <= g; gl++) { //para cada outro grupo g'
				memset(Ci, 0, sizeof(Ci));
				
				for (int n = 0; n < M; n++) { //para cada outra direção Omega'
					//fluxo angular centrado = média dos fluxos nas faces
					double psi_C = 0.5*(psiV(n, 0, i, j, gl) + psiV(n, 0, i, j+1, gl));

					//soma dos coeficientes internos (dentro dos somatórios)
					for (int p = 0; p < 13; p++) 
						Ci[p] += ci[p * M + n] * psi_C;
				}
				
				L[0] += SigS0(z, g, gl) * Ci[0];	//Ordem 0 (Y00)

				L[1] += SigS1(z, g, gl) * Ci[1];	//Ordem 1 (Y10)
				L[2] += SigS1(z, g, gl) * Ci[2];	//Ordem 1 (Y11)

				L[3] += SigS2(z, g, gl) * Ci[3];	//Ordem 2 (Y00)
				L[4] += SigS2(z, g, gl) * Ci[4];	//Ordem 2 (Y20)
				L[5] += SigS2(z, g, gl) * Ci[5];	//Ordem 2 (Y21)
				L[6] += SigS2(z, g, gl) * Ci[6];	//Ordem 2 (Y22)

				L[7] += SigS3(z, g, gl) * Ci[7];	//Ordem 3 (Y10)
				L[8] += SigS3(z, g, gl) * Ci[8];	//Ordem 3 (Y11)
				L[9] += SigS3(z, g, gl) * Ci[9];	//Ordem 3 (Y30)
				L[10]+= SigS3(z, g, gl) * Ci[10];	//Ordem 3 (Y31)
				L[11]+= SigS3(z, g, gl) * Ci[11];	//Ordem 3 (Y32)
				L[12]+= SigS3(z, g, gl) * Ci[12];	//Ordem 3 (Y33)
			}
			#pragma endregion
			#pragma region Cálculos dos fluxos espalhados a partir dos fluxos incidentes
			for (int m = 0; m < M; m++) {
				#pragma region espalhamento isotrópico (SigS0)
				double scatter0 = 0.25*L[0];
				#pragma endregion
				#pragma region espalhamento anisotrópico (SigS1, SigS2, SigS3)
				double scatter1 = ce[1*M+m]*L[1] +ce[2*M+m]*L[2];
				double scatter2 = ce[3*M+m]*L[3] +ce[4*M+m]*L[4] +ce[5*M+m]*L[5] +ce[6*M+m]*L[6];
				double scatter3 = ce[7*M+m]*L[7] +ce[8*M+m]*L[8] +ce[9*M+m]*L[9] +ce[10*M+m]*L[10] +ce[11*M+m]*L[11] +ce[12*M+m]*L[12];
				#pragma endregion
				double& psiS = psi(m, 0, i, j, g);
				psiS = scatter0 + scatter1 + scatter2 + scatter3;

				//phi0(i,j,g) += scatter0;
				//phi1(i,j,g) += scatter1;
				//phi2(i,j,g) += scatter2;
				//phi3(i,j,g) += scatter3;

				#pragma region verificando fluxo negativo para psiVout e psiHout
				#ifdef debug_fluxo_negativo
				if (psiS < 0) { //scatter pode gerar negativos dependendo da combinação de coeficientes
					printf("Scatter2D. fluxo negativo. (i,j,m,g)=(%d,%d,%d,%d) psiS(%14.10f)\n", i, j, m, g, psiS);
					negative_counter_psiS++;
				}
				#endif
				#ifdef corrige_fluxo_negativo_scatter
				if (psiS < 0)
					psiS = 0;
				#endif
				#pragma endregion
			}
			#pragma endregion
		}
	}
}

void Scatter2DIso(int g)
{
	double L[1];
	double Ci[1];
	double *ci = scatterCi.arr;
	double *ce = scatterCe.arr;
	int M = config.quadratura.direcoes;
	//int G = config.NumGrupos;

	//cálculo do termo de espalhamento (Psi_s) da equação de transporte
	for (int j = 0; j < nx; j++) { //para cada coluna i
				
		for (int i = 0; i < ny; i++) { //para cada linha j
			int z = Material(i, j) - 1;

			L[0] = 0;
			#pragma region Cálculo dos termos Ci e L
			for (int gl = 0; gl <= g; gl++) { //para cada outro grupo g'
				Ci[0] = 0;
				for (int q = 0; q < 4; q++) {
					for (int n = 0; n < M; n++) { //para cada outra direção Omega'
						int d = q*M + n;
						//fluxo angular centrado = média dos fluxos nas faces
						double psi_C = 0.5*(psiH(n, q, i, j, gl) + psiH(n, q, i+1, j, gl));
						Ci[0] += w[0] * psi_C;
					}
				}
				const double sigS0 = SigS0(z, g, gl);
				L[0] += sigS0 * Ci[0];
			}
			#pragma endregion
			#pragma region Cálculos dos fluxos espalhados a partir dos fluxos incidentes
			for (int q = 0; q < 4; q++) {
				for (int m = 0; m < M; m++) {
					double scatter = 0.0;
					#pragma region espalhamento isotrópico
					scatter = 0.25*L[0];
					#pragma endregion
					double& psiS = psi(m, q, i, j, g);
					psiS = scatter;

					#pragma region verificando fluxo negativo para psiVout e psiHout
					#ifdef debug_fluxo_negativo
					if (psiS < 0) {
						printf("Scatter2DIso. fluxo negativo. (i,j,m,g)=(%d,%d,%d,%d) psiS(%14.10f)\n", i, j, m, g, psiS);
						negative_counter_psiS++;
					}
					#endif
					#pragma endregion
				}
			}
			#pragma endregion
		}
	}
}

void Scatter2DStochastic(int g)
{
	//cálculo do termo de espalhamento (Psi_s) da equação de transporte
	double L;
	double Ci;
	double *ci = scatterCi.arr;
	double *ce = scatterCe.arr;
	int M = config.quadratura.direcoes;

	for (int j = 0; j < nx; j++) { //para cada coluna j
				
		for (int i = 0; i < ny; i++) { //para cada linha i
			int z = Material(i, j) - 1; //lê o material na posição (i,j)

			//L[0] = 0;
			#pragma region Cálculo dos termos Ci e L
			for (int gl = 0; gl <= g; gl++) { //para cada outro grupo g'
				Ci = 0;
				for (int q = 0; q < 4; q++) {
					for (int n = 0; n < M; n++) { //para cada outra direção Omega'
						int d = q*M + n;
						//fluxo angular centrado = média dos fluxos nas faces
						double psi_C = 0.5*(psiH(n, q, i, j, gl) + psiH(n, q, i+1, j, gl));
						Ci += w[0] * psi_C;
					}
				}
				const double sigS0 = SigS0(z, g, gl);
				L += sigS0 * Ci;
			}
			#pragma endregion
			#pragma region Cálculos dos fluxos espalhados a partir dos fluxos incidentes
			for (int q = 0; q < 4; q++) {
				for (int m = 0; m < M; m++) {
					double scatter = 0.25*L;
					psi(m, q, i, j, g) = 0.25*L;
				}
			}
			#pragma endregion
		}
	}
}

//Varredura da malha espacial (Método: Source Iteration - SI)
void Sweep2D(int g, int q)
{
	int D = config.quadratura.direcoes;
	int fx = (q == 0 || q == 3) ? 0 : 1; //q= 0,1,2,3 -> fx= 0 1 1 0
	int fy = (q == 0 || q == 1) ? 0 : 1; //q= 0,1,2,3 -> fy= 0 0 1 1
	double hx = config.MalhaHx, hy = config.MalhaHy;
	int xbeg = fx * (nx - 1), xend = (1 - fx)*(nx - 1), xinc = 1 - 2 * fx;
	int ybeg = fy * (ny-1),  yend = (1 - fy)*(ny-1),  yinc = 1 - 2 * fy;
	
	for (int j = xbeg; j != xend+xinc; j += xinc) {
		for (int i = ybeg; i != yend + yinc; i += yinc) {
			int zona = Material(i, j) - 1;
			double sigT = SigT(zona, g);
			int iIn = i + fy,		iOut = i + 1 - fy;
			int jIn = j + fx,		jOut = j + 1 - fx;
			
			for (int m = 0; m < D; m++) {                       //para cada direção m do quadrante q
				double& psiC    = psi (m, q, i,    j,    g);
				double& psiS    = psi (m, q, i,    j,    g);	//fluxo angular central (fluxo espalhado)
				double& psiVout = psiV(m, q, i,    jOut, g);	//fluxo angular emergente X
				double& psiVin  = psiV(m, q, i,    jIn,  g);	//fluxo angular incidente X
				double& psiHout = psiH(m, q, iOut, j,    g);	//fluxo angular emergente Y
				double& psiHin  = psiH(m, q, iIn,  j,    g);	//fluxo angular incidente Y
				double  psiExt  = sExt(m, q, i,    j,    g);    //fluxo angular externo
				double ex = 2*mu(m)/hx, ey = 2*eta(m)/hy;

				debug_fluxo_negativo_Sweep2D_in()

				#ifdef corrige_fluxo_negativo_sweep
				//calculo do fluxo central
				psiC = (ex*psiVin + ey * psiHin + psiS + psiExt) / (ex + ey + sigT);
				
				//cálculo do fluxo emergente na face vertical e correção do fluxo central
				psiVout = (psiC < psiVin / 2) ? 0 : 2 * psiC - psiVin;
				psiC = (psiC < psiVin / 2) ? 0.5*psiVin : psiC;

				//cálculo do fluxo emergente na face horizontal e correção do fluxo central e vertical
				psiHout = (psiC < psiHin / 2) ? 0 : 2 * psiC - psiHin;
				psiVout = (psiC < psiHin / 2) ? (psiHin + psiHout) - psiVin : psiVout;
				psiC = (psiC < psiHin / 2) ? 0.5*(psiHin + psiHout) : psiC;

				#else
				//calculo do fluxo central (psiC) e dos fluxos emergentes nas faces (psiVout, psiHout)
				psiC = (ex * psiVin + ey * psiHin + psiS + psiExt) / (ex + ey + sigT);
				psiVout = 2 * psiC - psiVin;
				psiHout = 2 * psiC - psiHin;
				//calcula o fluxo escalar
				phi(i, j, g) += 0.25 * psiC * w(m);
				#endif

				debug_fluxo_negativo_Sweep2D_out()
			}
		}
	}
}
#pragma endregion


//Inicializa os tipos de materiais em cada ponto da malha
void InicializaMateriais()
{
	//malha de materiais (0: vácuo, 1: sadio, 2: tumor)
	Material.Resize(ny, nx);

	//dimensões físicas do domínio
	double w = config.MalhaSx;
	double h = config.MalhaSy;

	//discretização do domínio
	int nx = config.MalhaNx;
	int ny = config.MalhaNy;

	//raio do domínio circular
	double ccx = config.MalhaSx / 2;
	double ccy = config.MalhaSy / 2;
	double cr = min(config.MalhaSx, config.MalhaSy) / 2;

	//posição e dimensões físicas do tumor
	double tcx = config.TumorX;
	double tcy = config.TumorY;
	double tsx = config.TumorSx;
	double tsy = config.TumorSy;
	double tr = min(config.TumorSx, config.TumorSy) / 2;

	if (config.GeometriaDominio == TipoGeometriaDominio::GeometriaDominioRetangular)
	{
		Material.Set(TipoTecido::TecidoSadio);
		if (tsx == 0 || tsy == 0)
			return;

		if (config.GeometriaTumor == TipoGeometriaTumor::GeometriaTumorCircular)
		{
			for (int i = 0; i < ny; i++)
			{
				for (int j = 0; j < nx; j++)
				{
					double y = ((double)i / (double)(ny - 1)) * w;
					double x = ((double)j / (double)(nx - 1)) * h;
					double dy = y - tcy;
					double dx = x - tcx;
					double d = sqrt(dx*dx + dy * dy);
					if (d < tr)
						Material(i, j) = TipoTecido::TecidoTumoral;
				}
			}
		}
		else if (config.GeometriaTumor == TipoGeometriaTumor::GeometriaTumorRetangular)
		{
			for (int i = 0; i < ny; i++)
			{
				for (int j = 0; j < nx; j++)
				{
					double y = ((double)i / (double)(ny - 1)) * w;
					double x = ((double)j / (double)(nx - 1)) * h;
					double dy = abs(y - tcy);
					double dx = abs(x - tcx);
					if ((dy < tsy / 2) && (dx < tsx / 2))
						Material(i, j) = TipoTecido::TecidoTumoral;
				}
			}
		}
		else if (config.GeometriaTumor == TipoGeometriaTumor::GeometriaTumorTriangular)
		{
			double x1 = tcx, y1 = tcx;
			double x2 = tcx + tsx, y2 = tcy;
			double x3 = tcx + tsx, y3 = tcy + tsy;
			for (int i = 40; i < 80; i++)
			{
				for (int j = i; j < 80; j++)
				{
					Material(i, j) = TipoTecido::TecidoTumoral;
				}
			}
		}
	}
	else if (config.GeometriaDominio == TipoGeometriaDominio::GeometriaDominioRetangular)
	{		
		//1) dentro do circulo tumoral					: tecido 2
		//2) entre circulo tumoral e circulo cerebral	: tecido 1
		//3) fora do circulo cerebral					: tecido 0
		Material.Set(TipoTecido::TecidoVacuo);

		for (int i = 0; i < ny; i++)
		{
			for (int j = 0; j < nx; j++)
			{
				double y = ((double)i / (double)(ny - 1)) * w;
				double x = ((double)j / (double)(nx - 1)) * h;
				double dy = y - tcy;
				double dx = x - tcx;
				double d = sqrt(dx*dx + dy * dy);
				if (d < tr)
					Material(i, j) = TipoTecido::TecidoTumoral;
			}
		}
	}

	print(Material, outDir + "Material");
	//printMaterial(Material, outDir + "Massa");
}

//Leitura das fontes externas
void InicializaFonteFixa()
{
	int M = config.quadratura.direcoes;
	int G = config.NumGrupos;

	//fronteira esquerda com fluxo para direita
	if (config.OrigemFluxoEsq == 1) {
		int ybeg = (config.OrigemFluxoEsqInicio / config.MalhaSy)*config.MalhaNy;
		int yend = (config.OrigemFluxoEsqFim / config.MalhaSy)*config.MalhaNy;
		double intensidade = (config.PotenciaFonte / fabs(ybeg - yend)) / (2*M);		
		for (int i = ybeg; i < yend; i++) {
			for (int g = 0; g < G; g++) {
				for (int m = 0; m < M; m++) {
					int j = 0;
					if (config.ModoFortran)
					{
						sExt(m, 0, i, j, g) = 1;
						sExt(m, 3, i, j, g) = 1;
					}
					else
					{
						psiV(m, 0, i, j, g) = intensidade;
						psiV(m, 3, i, j, g) = intensidade;
					}
				}
			}
		}
		if (SalvarFluxoExterno)
			printGroupOrdinateRowCol(sExt, "sExt");
	}
	//fronteira direita com fluxo para esquerda
	if (config.OrigemFluxoDir == 1) {
		int ybeg = (config.OrigemFluxoDirInicio / config.MalhaSy)*config.MalhaNy;
		int yend = (config.OrigemFluxoDirFim / config.MalhaSy)*config.MalhaNy;
		double intensidade = (config.PotenciaFonte / fabs(ybeg - yend)) / (2 * M);
		for (int i = ybeg; i < yend; i++) {
			for (int g = 0; g < G; g++) {
				for (int m = 0; m < M; m++) {
					int j = nx;
					if (config.ModoFortran)
					{
						sExt(m, 1, i, j-1, g) = 1;
						sExt(m, 2, i, j-1, g) = 1;
					}
					else
					{
						psiV(m, 1, i, j, g) = intensidade;
						psiV(m, 2, i, j, g) = intensidade;
					}
				}
			}
		}
		if (SalvarFluxoExterno)
			printGroupOrdinateRowCol(psiV, "sExt");
	}
	//fronteira inferior com fluxo para cima
	if (config.OrigemFluxoInf == 1) {
		int xbeg = (config.OrigemFluxoInfInicio / config.MalhaSx)*config.MalhaNx;
		int xend = (config.OrigemFluxoInfFim / config.MalhaSx)*config.MalhaNx;
		double intensidade = (config.PotenciaFonte / fabs(xbeg - xend)) / (2 * M);
		for (int j = xbeg; j < xend; j++) {
			for (int g = 0; g < G; g++) {
				for (int m = 0; m < M; m++) {
					int i = 0;
					if (config.ModoFortran)
					{
						sExt(m, 0, i, j, g) = 1;
						sExt(m, 1, i, j, g) = 1;
					}
					else
					{
						psiH(m, 0, i, j, g) = intensidade;
						psiH(m, 1, i, j, g) = intensidade;
					}
				}
			}
		}
		if (SalvarFluxoExterno)
			printGroupOrdinateRowCol(psiH, "sExt");
	}
	//fronteira superior com fluxo para baixo
	if (config.OrigemFluxoSup == 1) {
		int xbeg = (config.OrigemFluxoSupInicio / config.MalhaSx)*config.MalhaNx;
		int xend = (config.OrigemFluxoSupFim / config.MalhaSx)*config.MalhaNx;
		double intensidade = (config.PotenciaFonte / fabs(xbeg - xend)) / (2 * M);
		for (int j = xbeg; j < xend; j++) {
			for (int g = 0; g < G; g++) {
				for (int m = 0; m < M; m++) {
					int i = ny;
					if (config.ModoFortran)
					{
						sExt(m, 2, i-1, j, g) = 1;
						sExt(m, 3, i-1, j, g) = 1;
					}
					else
					{
						psiH(m, 2, i, j, g) = intensidade;
						psiH(m, 3, i, j, g) = intensidade;
					}
				}
			}
		}
		if (SalvarFluxoExterno)
			printGroupOrdinateRowCol(psiH, "sExt");
	}
}

//TODO: Concluir
//void InitSource2D()
//{
//	int M = config.quadratura.direcoes;
//	int G = config.NumGrupos;
//
//	Dimension2<char> fonte;
//	fonte.Resize(nnx, nny);
//
//	//varrer o domínio e pra cada célula do interior, verificar se é vizinho de célula de feixe
//	//se célula feixe é vizinho esq, definir fluxo na face esq
//	//se célula feixe é vizinho inf, definir fluxo na face inf
//	//se célula feixe é vizinho dir, definir fluxo na face dir
//	//se célula feixe é vizinho sup, definir fluxo na face sup
//
//	//fluxo para direita
//	if (config.OrigemFluxoEsq == 1) {
//		for (int j = config.OrigemFluxoEsqInicio; j <= config.OrigemFluxoEsqFim; j++) {
//			fonte(0, j) = 1;
//		}
//	}	
//}

//Calcula os fluxos escalares nos centros das células.
//Entrada	:	Fluxos angulares nos centros das células "psi"
//Saída		:	Fluxos escalares nos centros das células "phi"
void CalcScalarFluxCells2D()
{
	int i, j, g, q, m, M = config.quadratura.direcoes, G = config.NumGrupos;
	double phiSum, psiC;

	//#pragma omp parallel for shared(psiV, phi, w) reduction(+:phiSum) private(j, i, g, q, m, psiC)
	for (g = 0; g < G; g++) { //para cada grupo de energia
		for (j = 0; j < nx; j++) { //para cada coluna da malha fina	
			for (i = 0; i < ny; i++) { //para cada linha da malha fina
				phiSum = 0.0;
				for (q = 0; q < 4; q++) { //para cada quadrante
					for (m = 0; m < M; m++) { //para cada ordenada
						//soma ponderada dos fluxos angulares centrais
						//contabilizamos somente os fluxos positivos
						phiSum += 0.25 * w(m) * abs(psi(m, q, i, j, g));
						//double psiLeft = psiV(m, q, i, j, g);
						//double psiRight = psiV(m, q, i, j+1, g);
						//double psiBottom = psiH(m, q, i, j, g);
						//double psiTop = psiH(m, q, i+1, j, g);
						//double psiMedio = 0.25 * (psiLeft + psiRight + psiBottom + psiTop);
						//phiSum += 0.25 * w(m) * psiMedio;
					}
				}
				phi(i, j, g) = phiSum; //max(0.0, phiSum);
			}
		}
	}
}

//TODO adimensionalizar
void CalcDoseRadicao()
{
	int G = config.NumGrupos;

	for (int g = 0; g < G; g++) { //para cada grupo de energia

		for (int j = 0; j < nx; j++) { //para cada coluna da malha fina	

			for (int i = 0; i < ny; i++) { //para cada linha da malha fina	

				//seção de choque macroscópica de absorção na posição (i,j)
				int zona = Material(i, j) - 1;
				double& sigA = SigA(zona, g);

				//Et: Energia liberada na reação em MeV
				double Et = 2.31;

				// constante de conversão de MeV/gr.s para Gy/h
				const double c = 5.76 * 1E-7;

				//calculamos a dose
				dose(i,j,g) = phi(i,j,g) * sigA * Et * c;
			}
		}
	}

	//printDose(dose, 29, outDir + "Dose30");
	//printDose(phi, 29, outDir + "Phi30");
}

//TODO concluir
void CalcCrescimento()
{
	//0) definir o valor da massa inicial.
	//1) loop externo no tempo entre t=0 e t=T.

	double dt = 0.005; //passo de tempo
	//Coeficientes------------------------------------------------------------ -
	double D = 0.05;                    //Coeficiente de difusão 0.0039 mm ^ 2 / dia
	double rho = 0.8;                     //Coeficiente de proliferação 0.0453 / dia
	double R = -1.2;                    //Coeficiente de reação
	double alpha = 0.0305;
	double hx = config.MalhaHx, hy = config.MalhaHy;
	Dimension2<double>& C = massa;

	for (int j = 1; j < nx-1; j++) { //para cada coluna da malha espacial

		for (int i = 1; i < ny-1; i++) { //para cada linha da malha espacial

			double& c = massa(i, j);
			double& cL = massa(i, j - 1);
			double& cR = massa(i, j + 1);
			double& cB = massa(i - 1, j);
			double& cT = massa(i + 1, j);

			double diffusion = D * (cL + cR + cB + cT - 4 * c) / (hx*hy);
			double proliferation = rho * c;
			double reaction = R * c;

			//calculamos a dose
			c += dt * (diffusion + proliferation + reaction);

			//Boundary Condition Neumann : Sem cresimento para fora do domínio
			for (int j = 0; j < ny; j++) C(0     , j) = (4 * C(     1, j) - C(2, j)) / 3;
			for (int j = 0; j < ny; j++) C(nx - 1, j) = (4 * C(nx - 2, j) - C(nx - 3, j)) / 3;
			for (int i = 0; i < nx; i++) C(i     , 0) = (4 * C(i     , 1) - C(i, 1)) / 3;
			for (int i = 0; i < nx; i++) C(i, ny - 1) = (4 * C(i     , ny - 2) - C(i, ny - 3)) / 3;
		}
	}
}

//verifica se os fluxos angulares centrais são as médias dos fluxos angulares nas faces
void VerificaDD()
{

}

//Salva os fluxos escalar e angular em arquivos texto.
void Saida(float tempo, int iteracoes)
{
	printf("minHx(%f) minHy(%f)\n", minHx, minHy);
	stringstream desc;
	//desc << ".S" << config.OrdemQuadratura << "_P" << config.OrdemEspalhamento << "_X" << nx << "_Y" << ny;

	double minPhi = phi.Min(), maxPhi = phi.Max();
	double minPsi = psi.Min();
	double minPsiV = psiV.Min();
	double minPsiH = psiH.Min();
	double minDose = dose.Min(), maxDose = dose.Max();

	#pragma region log dos resultados
	FILE* fileID = fopen("resultado.txt", "a");

	fprintf(fileID, "\nSimulação: %s\n", return_current_time_and_date().c_str());
	fprintf(fileID, "Cenario: %s\n", cenario.c_str());

	string anisotropia = config.OrdemEspalhamento == 0 ? "on" : "off";

	fprintf(fileID, "Fluxo Escalar 2D: Grade(%d x %d). Grupos(%d). Direções(%d) Isotropico(%s) Potencia(%f)\n", 
		nx, ny, config.NumGrupos, config.quadratura.ordenadas, anisotropia.c_str(), config.PotenciaFonte);
	fprintf(fileID, "Fluxos (Mínimo, Máximo) = (%.10f, %.10f)\n", minPhi, maxPhi);
	fprintf(fileID, "Doses (Mínimo, Máximo) = (%.10f, %.10f)\n", minDose, maxDose);

	fprintf(fileID, "Verificando Fluxos: ");
	stringstream negativoEncontrado;
	if (psi.Min() < 0) negativoEncontrado << " psi " << minPsi << " ";
	if (psiV.Min() < 0) negativoEncontrado << " psiV " << minPsiV << " ";
	if (psiH.Min() < 0) negativoEncontrado << " psiH " << minPsiH << " ";
	if (phi.Min() < 0) negativoEncontrado << " phi ";
	if (negativoEncontrado.str().size() == 0) 
		negativoEncontrado << "Totalmente positivos";
	
	fprintf(fileID, "%s\n", negativoEncontrado.str().c_str());

	fprintf(fileID, "Tempo(s): %f. Iterações: %d\n", tempo, iteracoes);

	fclose(fileID);
	#pragma endregion

	SaveResult(minPhi, maxPhi, minDose, maxDose, negativoEncontrado.str(), iteracoes, tempo);

	SalvarResiduo();

	printf("Resultados da simulação:\n");
	printf("Fluxo Escalar 2D: Grade(%d x %d). Grupos(%d). Direções(%d)\n", nx, ny, config.NumGrupos, config.quadratura.ordenadas);
	printf("Fluxos (Mínimo, Máximo) = (%.10f, %.10f)\n", minPhi, maxPhi);

	printf("\nSalvando os resultados...\n");

	if (SalvarFluxoMedio) {
		printf("  Salvando Fluxo Escalar (phi)\n");
		printPhiIJG(phi, outDir + "phi");
	}
	if (config.CalcularDose) {
		printf("  Salvando Dose\n");
		printPhiIJG(dose, outDir + "dose");
	}
	if (SalvarFluxoAngularCentral) {
		printf("  Salvando Fluxo Angular Central (psiC)\n");
		printGroupOrdinateRowCol(psi, outDir + "psiC");
	}
	if (SalvarFluxoAngularVert) {
		printf("  Salvando Fluxo Angular Vertical (psiV)\n");
		printGroupOrdinateRowCol(psiV, outDir + "psiV");
	}
	if (SalvarFluxoAngularHoriz) {
		printf("  Salvando Fluxo Angular Horizontal (psiH)\n");
		printGroupOrdinateRowCol(psiH, outDir + "psiH");
	}
	if (SalvarFluxoMedioTecPlot) {
		printf("  Salvando Fluxo Escalar (phi) em Tecplot\n");
		FileWriter::WriteTecplot3D(outDir + "FluxoMedio", phi);
	}
	if (SalvarFluxoMedioBMP) {
		printf("  Salvando Fluxo Escalar (phi) em BMP\n");
		FileWriter::WriteBMP(outDir + "FluxoMedio", phi);
	}
	if (SalvarFluxoMedioVTK) {
		printf("  Salvando Fluxo Escalar (phi) em VTK (ParaView)\n");
		FileWriter::WriteVTK(cenario + "FluxoMedio", phi);
	}
}

//Calcula a difrença entre as soluções de fluxo escalar do passo "anterior" e "atual"
bool EstadoEstacionario()
{
	double erro = 0.0;
	bool result = false;
	int G = config.NumGrupos;

	for (int g = 0; g < G; g++) {
		for (int j = 0; j < nx; j++) {
			for (int i = 0; i < ny; i++) {
				double diff = abs(phi(i, j, g) - phiOld(i, j, g));
				if (phi(i, j, g) != 0.0)
					diff = (diff / abs(phi(i, j, g))) * 100;
				erro = max(erro, diff);
			}
		}
	}
	//se a diferença entre as duas soluções for muito pequena, então a solução aproximada convergiu pra solução exata
	if (erro < config.tolerancia)
		result = true;

	residuos.push_back(erro);
	printf("  Resíduo: %.10f\n", erro);
	return result;
}

//Alterna as soluções de fluxo escalar do passo "anterior" e "atual"
void Update()
{
	double* temp = phiOld.arr;
	phiOld.arr = phi.arr;
	phi.arr = temp;
}

void onExit()
{
	if (readStream2.is_open())
		readStream2.close();
}

int main(int argc, char* argv[])
{
	//configura para aceitar a impressão de carecteres acentuados
	setlocale(LC_CTYPE, "Portuguese");		

	if (argc == 2 && strcmp(argv[1],"test")==0)
	{
		UnitTest::Test();
		return 0;
	}
	else if (argc > 2 && strcmp(argv[1], "test") == 0)
	{
		UnitTest::RunTest(argv[2]);
		return 0;
	}
	else if (argc >= 2)
	{
		cenario = argv[1];
		outDir = "Saida/" + cenario + "/";
		configPrincipal = "Entrada/" + cenario + ".txt";
	}

	atexit(onExit);

	Start();
	std::cout << "Fim da simulação" << std::endl;

	if (config.RodarPython.size() > 0)
	{
		//string cmd = "python.exe python/posSimulacao.py " + cenario + "True True False";
		string cmd = config.RodarPython;
		system(cmd.c_str());
	}

	return 0;
}
