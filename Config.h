#pragma once
#include "QuadratureSn.h"
#include "Enums.h"
#include <string>

class Config
{
public:
	Config();
	~Config();
	void InitSn2D(int N);
public:
	//número de dimensões do domínio espacial
	int NumDimensoesEspaciais;

	//ordem da quadratura angular de espalhamento (4)
	int OrdemQuadratura;
	QuadratureSn quadratura;

	//número de grupos de energia (30)
	int NumGrupos;

	//número de materiais (2) do domínio
	int NumMateriais;

	//< class:Malha
	//número de regiões em X (5) e Y (5) da malha grossa
	//int NumRegioesX;
	//int NumRegioesY;
	//>

	//ordem de varredura dos quadrantes do método DD (quadrantes 1,2,3,4)
	//int OrdemVarredura[4];
	
	//ordem de espalhamento (0: isotrópico. 1,2,3: anisotrópico)
	int OrdemEspalhamento;

	TipoEspalhamento TipoEspalhamento;

	std::string ArquivoDados; //dados30.dat

	std::string ArquivoQuadratura; //Lq04.dat

	//tolerância (1e-6) do erro de convergência da solução
	double tolerancia;

	//Seção de Choque de Absorção do Boro
	std::string SigmaA;

	//seções de choque do tecido sadio
	std::string Tecido1_SigmaT;
	std::string Tecido1_SigmaS0;
	std::string Tecido1_SigmaS1;
	std::string Tecido1_SigmaS2;
	std::string Tecido1_SigmaS3;

	//seções de choque do tecido doente
	std::string Tecido2_SigmaT;
	std::string Tecido2_SigmaS0;
	std::string Tecido2_SigmaS1;
	std::string Tecido2_SigmaS2;
	std::string Tecido2_SigmaS3;

	//número máximo de iterações do loop principal
	int maxIterations;
	
	//número fixo de iterações
	int iterations;

	TipoGeometriaTumor GeometriaTumor;
	TipoGeometriaDominio GeometriaDominio;

	int OrigemFluxoEsq;
	double OrigemFluxoEsqInicio;
	double OrigemFluxoEsqFim;

	int OrigemFluxoInf;
	double OrigemFluxoInfInicio;
	double OrigemFluxoInfFim;

	int OrigemFluxoDir;
	double OrigemFluxoDirInicio;
	double OrigemFluxoDirFim;

	int OrigemFluxoSup;
	double OrigemFluxoSupInicio;
	double OrigemFluxoSupFim;

	double PotenciaFonte;

	//tamanho e refino da malha
	int MalhaNx, MalhaNy, MalhaNz;
	double MalhaSx, MalhaSy, MalhaSz;
	double MalhaHx, MalhaHy, MalhaHz;

	//posição e tamanho do tumor
	double TumorX, TumorY, TumorZ;
	double TumorSx, TumorSy, TumorSz;

	//habilita o paralelismo da função Sweep
	bool ParallelSweep;

	bool OptimizeMemory;

	//habilita o cáculo da Dose após o cálculo do Fluxo Escalar
	bool CalcularDose;

	//habilita o cálculo do Crescimento após o cálculo da dose
	bool CalcularCrescimento;

	std::string RodarPython;

	bool ModoFortran;
};

