#include "FileWriter.h"
#include "Dimension.h"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#pragma warning (disable : 4231)
#pragma warning (disable : 3180)
//#include <mgl2/base.h>
//#include <mgl2/mgl.h>
//#include <mgl2/font.h>
//#include <mgl2/eval.h>
using namespace std;


FileWriter::FileWriter()
{
}


FileWriter::~FileWriter()
{
}

//Escreve arquivo ".dat" para TecPlot (um arquivo para cada plano XY de dados)
void FileWriter::WriteTecplot2D(std::string filename, Dimension3<double>& data)
{
	//Extensão para Tecplot
	int linhas	= data.n2;	//Número de linhas
	int colunas = data.n1;	//Número de colunas
	int planos	= data.n3;	//Número de planos
	int digits  = 1 + (int)log10((double)planos);

	//Cria o arquivo
	ofstream writer;

	for (int k = 0; k < planos; k++)
	{
		stringstream path;
		path << "saida/" << filename << "-" << setw(digits) << setfill('0') << (k+1) << ".dat";
		writer.open (path.str());
		writer << std::fixed << std::setprecision(10);
	
		//Escreve o cabeçalho para o tecplot
		writer << "TITLE='Grid'\n"															//Título
				<< "VARIABLES='X','Y','Z','STATE'\n"										//Variáveis
				<< "ZONE\n"																	
				<< " T=\"\", I=" << colunas << " J=" << linhas << " K=" << 1 << " F=POINT\n";	//Dimensões da malha X, Y, Z

		for (int i = 0; i < linhas; i++)
		{
			for (int j = 0; j < colunas; j++)
			{
				//Escreve o valor de cada posição (x, y, z)
				writer << j << "\t" << i << "\t" << k << "\t" << data(j, i, k) << "\n";
			}
		}

		//Fecha o arquivo
		writer.close();
	}
}

//Escreve arquivo ".dat" para TecPlot (arquivo único com todos os planos XY de dados)
void FileWriter::WriteTecplot3D(std::string filename, Dimension3<double>& data)
{
	//Extensão para Tecplot
	int linhas	= data.n2;	//Número de linhas
	int colunas = data.n1;	//Número de colunas
	int planos	= data.n3;	//Número de planos
	//int digits  = 1 + (int)log10((double)planos);
	//if (planos == 0) planos = 1;
	ofstream writer;

	stringstream path;
	path << filename << ".dat";
	writer.open (path.str());

	//Escreve o cabeçalho para o tecplot
	writer << "TITLE='Grid'\n"																//Título
		<< "VARIABLES='X','Y','Z','STATE'\n"												//Variáveis
		<< "ZONE\n"																	
		<< " T=\"\", I=" << colunas << " J=" << linhas << " K=" << planos << " F=POINT\n";	//Dimensões da malha X, Y, Z

	for (int k = 0; k < planos; k++)
	{		
		writer << std::fixed << std::setprecision(10);	

		for (int i = 0; i < linhas; i++)
		{
			for (int j = 0; j < colunas; j++)
			{
				//Escreve o valor de cada posição (x, y, z)
				writer << j << "\t" << i << "\t" << k << "\t" << data(j, i, k) << "\n";
			}
		}
	}

	//Fecha o arquivo
	writer.close();
}

//Escreve arquivo ".vtk" para Paraview
void FileWriter::WriteVTK(std::string filename, Dimension3<double>& data)
{
	int linhas	= data.n2;	//Número de linhas
	int colunas = data.n1;	//Número de colunas
	int planos	= data.n3;	//Número de planos
	int tamanho = data.n1 * data.n2 * data.n3;
	int c = 0;
	ofstream writer;

	stringstream path;
	path << filename << ".vtk";
	writer.open (path.str());
	writer << std::fixed << std::setprecision(10);

	//Escreve o cabeçalho VTK
	writer << "# vtk DataFile Version 3.0\n"
		<< "vtk output\n"
		<< "ASCII\n"
		<< "DATASET STRUCTURED_GRID\n"
		<< "DIMENSIONS " << colunas << " " << linhas << " " << planos << "\n"
		<< "POINTS " << tamanho << " int\n";

	for (int k = 0; k < planos; k++)
	{	
		for (int i = 0; i < linhas; i++)
		{
			for (int j = 0; j < colunas; j++)
			{
				//Escreve coordenadas (x, y, z)
				writer << j << "\t" << i << "\t" << k << "\t";

				//Pula linha após escrever 3 grupos de 3 coordenadas (9 dígitos)
				if (c % 3 == 2) writer << "\n";
				c++;
			}
		}
	}

	writer << "\nPOINT_DATA " << tamanho << "\n"
		<< "FIELD Estado 1\n"
		<< "State 1 " << tamanho << " double\n"; //pode ser "int" ou "double"

	int ind = 0;
	for (int k = 0; k < planos; k++)
	{	
		for (int i = 0; i < linhas; i++)
		{
			for (int j = 0; j < colunas; j++)
			{
				//Escreve estados da matriz
				writer << data(j, i, k) << "\t";

				//Pula linha após escrever 9 dígitos
				if (ind % 9 == 8) writer << "\n";
				ind++;
			}
		}
	}
	

	//Fecha o arquivo
	writer.close();
}

//Escreve arquivo ".bmp" usando o MathGL
void FileWriter::WriteBMP(std::string filename, Dimension3<double>& data)
{
	////Extensão para Tecplot
	//int linhas	= data.n2;	//Número de linhas
	//int colunas = data.n1;	//Número de colunas
	//int planos	= data.n3;	//Número de planos
	//int digits  = 1 + (int)log10((double)planos);

	//mglGraph* gr = new mglGraph();
	//mglData image;

	////Define a largura e altura da superfície de desenho
	//gr->SetSize(600, 600);

	////define a qualidade padrão de desenho
	//gr->SetQuality(MGL_DRAW_NORM);

	//for (int k = 0; k < planos; k++)
	//{
	//	stringstream path;
	//	path << filename << "-" << setw(digits) << setfill('0') << (k+1) << ".bmp";

	//	//limpa a superfície de desenho
	//	gr->Clf();

	//	long n = colunas, m = linhas;
	//	image.Create(n, m);

	//	double minValue = DBL_MAX;
	//	double maxValue = DBL_MIN;

	//	for (long j = 0; j<m; j++)	for (long i = 0; i<n; i++)
	//	{
	//		if (data(i, j, k) < minValue) minValue = data(i, j, k);
	//		if (data(i, j, k) > maxValue) maxValue = data(i, j, k);
	//	}

	//	double delta = maxValue - minValue;
	//	if (abs(delta) <= DBL_EPSILON) delta = 1;

	//	for (long j = 0; j<m; j++)	for (long i = 0; i<n; i++)
	//	{
	//		//obtém o valor normalizado entre -1 e +1
	//		double value = -1 + 2*((data(i, j, k) - minValue)/(delta));
	//		
	//		//grava o valor na imagem do MathGL
	//		long ind = i + n*j;
	//		image.a[ind] = value;
	//	}

	//	//Adiciona o título
	//	//gr->Title("Campo Escalar 2D");
	//
	//	//Coloca o contorno e pontilhado ao redor da imagem
	//	gr->Box();

	//	//Plota a imagem na superfície de desenho
	//	gr->Dens(image);
	//
	//	//Salva a superfície no arquivo de imagem
	//	gr->WriteBMP(path.str().c_str());
	//}

	//delete gr;
}