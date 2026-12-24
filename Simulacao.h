#pragma once
#include "ConfigReader.h"
#include "Enums.h"
#include "Dimension.h"

#pragma region Funções

void Start();
void ReadMainConfig(ConfigReader& reader);
void ReadDataConfig(ConfigReader& reader);
void Initialize();
void Sweep2D(int g, int q);
void Sweep3D(int g, int q);
void InicializaFonteFixa();
void InicializaMateriais();
void Saida(float tempo, int iteracoes);
void InitScatter2D();
void Scatter2D(int g);
void Scatter2DIso(int g);
void Scatter2DStochastic(int g);
void Scatter3DIso(int g);
bool EstadoEstacionario();
void Update();
void CalcScalarFluxCells2D();
void CalcDoseRadicao();
void CalcCrescimento();
int Simulacao2D();
void Simulacao3D();
void VerificaDD();

#pragma endregion