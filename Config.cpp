#include "Config.h"


Config::Config()
{
	//ordem da quadratura
	//quadratura = QuadratureSn(4);
	NumGrupos = 0;
	NumMateriais = 0;
	//NumRegioesX = 0;
	//NumRegioesY = 0;
	//memset(OrdemVarredura, 0, sizeof(OrdemVarredura));
	tolerancia = 1e-9;
	CalcularDose = false;
	CalcularCrescimento = false;
}

Config::~Config()
{
}

void Config::InitSn2D(int N)
{
	quadratura = QuadratureSn(N);	
}
