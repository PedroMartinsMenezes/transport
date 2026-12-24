#include <iostream>
#include <string>
#include <thread>
#include "UnitTest.h"
#include "Dimension.h"
#include "FileWriter.h"
#pragma warning (disable : 4231)
#pragma warning (disable : 3180)
//#include <mgl2/base.h>
//#include <mgl2/mgl.h>
//#include <mgl2/font.h>
//#include <mgl2/eval.h>
#include "Config.h"
#include "Dimension.h"
#include "Simulacao.h"
#include "DataAccess.h"
using namespace std;

#pragma region Variáveis
extern Config config;
extern int nnx;						//Número total de faces verticais
extern int nny;						//Número total de faces horizontais
extern int nnz;						//Número total de faces frontais
extern int nx;							//Número total de nós X
extern int ny;							//Número total de nós Y
extern int nz;							//Número total de nós Z

extern Dimension1<int> MacroNx;		//Interva-los da i-ésima região X do domínio retangular (10 10 10)
extern Dimension1<int> MacroNy;		//Interva-los da j-ésima região Y do domínio retangular (10 10 10)
extern Dimension1<double> MacroHx;		//Tamanho (cm) da i-ésima região X do domínio retangular (2 2 2)
extern Dimension1<double> MacroHy;		//Tamanho (cm) da j-ésima região Y do domínio retangular (2 2 2)
extern Dimension1<double> MicroHx;		//Tamanho (cm) do intervalo da i-ésima região X do domínio retangular (.2 .2 .2)
extern Dimension1<double> MicroHy;		//Tamanho (cm) do intervalo da i-ésima região X do domínio retangular (.2 .2 .2)
extern Dimension1<int> MacroStartX;	//lê as posições inicias de varredura horizontal pra direita (2 2 2) (MacroStartX)
extern Dimension1<int> MacroEndX;		//lê as posições finais de varredura horizontal pra esquerda (4 4 4) (ScanLineEnd)
extern Dimension1<int> MicroEndX;		//Posições finais de X na malha fina para cada região (0, 10, 20, 30, 0)
extern Dimension1<int> MicroEndY;		//Posições finais de Y na malha fina para cada região (0, 10, 20, 30, 0)
extern Dimension1<double> mu;			//Componentes X das ordenadas (Mu)
extern Dimension1<double> eta;			//Componentes Y das ordenadas (Eta)
extern Dimension1<double> ksi;			//Componentes Z das ordenadas (Ksi)
extern Dimension1<double> w;			//Pesos das ordenadas discretas (omega)
extern Dimension1<int> sinalX;			//Sinal X dos Quadrantes 1/2/3/4 = 1/-1/-1/1
extern Dimension1<int> sinalY;			//Sinal Y dos Quadrantes 1/2/3/4 = 1/1/-1/-1

extern Dimension2<int> MacroZonas;		//Zonas materiais (0: Vácuo, 1: Sadio, 2: Tumor) da malha grossa. Usado pra criar o MicroZonas.
extern Dimension2<char> Material;		//Zonas materiais (0: Vácuo, 1: Sadio, 2: Tumor) da malha fina.
extern Dimension3<int> MicroZonas3D;	//Zonas materiais (0: Vácuo, 1: Sadio, 2: Tumor) da malha fina.
extern Dimension2<double> SigA;		//Seção de Choque de Absorção (Absortion Cross Section: Sigma_a) do material e grupo de energia.
extern Dimension2<double> SigT;		//Seção de Choque Total (Total Cross Section: Sigma_t) do material e grupo de energia.
extern Dimension2<double> DUMMY2;		//Usado pela função READ

extern Dimension3<double> SigS0;		//Momento 0 da Seção de Choque de Espalhamento (Scattering Cross Section: Sigma_s)
extern Dimension3<double> SigS1;		//Momento 1 da Seção de Choque de Espalhamento (Scattering Cross Section: Sigma_s)
extern Dimension3<double> SigS2;		//Momento 2 da Seção de Choque de Espalhamento (Scattering Cross Section: Sigma_s)
extern Dimension3<double> SigS3;		//Momento 3 da Seção de Choque de Espalhamento (Scattering Cross Section: Sigma_s)

extern Dimension3<double> phiV;		//Fluxo escalar nas faces verticais dos nós (Phi X)
extern Dimension3<double> phiVold;		//Fluxo escalar nas faces verticais dos nós (iteração anterior) (Phi X)
extern Dimension3<double> phiH;		//Fluxo escalar nas faces horizontais dos nós (Phi Y)
extern Dimension3<double> phiHold;		//Fluxo escalar nas faces horizontais dos nós (iteração anterior) (Phi Y)

extern Dimension4<double> phi3V;		//Fluxo escalar nas faces verticais dos nós (Phi X)
extern Dimension4<double> phi3Vold;	//Fluxo escalar nas faces verticais dos nós (iteração anterior) (Phi X)
extern Dimension4<double> phi3H;		//Fluxo escalar nas faces horizontais dos nós (Phi Y)
extern Dimension4<double> phi3Hold;	//Fluxo escalar nas faces horizontais dos nós (iteração anterior) (Phi Y)
extern Dimension4<double> phi3F;		//Fluxo escalar nas faces horizontais dos nós (Phi Z)
extern Dimension4<double> phi3Fold;	//Fluxo escalar nas faces horizontais dos nós (iteração anterior) (Phi Z)

extern Dimension5<double> sExt;		//Fluxos Angulares Externos (Psi ext)
extern Dimension5<double> psiV;		//Fluxos Angulares nas faces verticais (Psi X)
extern Dimension5<double> psiH;		//Fluxos Angulares nas faces horizontais (Psi Y)
extern Dimension5<double> psiF;		//Fluxos Angulares nas faces frontais (Psi Z)
extern Dimension5<double> psi;			//Fluxos Angulares nos centros dos nós (Psi)

extern Dimension3<double> phi;			//Fluxo escalar nos centros dos nós (Phi)
extern Dimension3<double> dose;		//Dose de radiação

extern Dimension1<double> scatterCi;	//Coeficientes internos da expansão dos polinômios de Legendre
extern Dimension1<double> scatterCe;	//Coeficientes externos da expansão dos polinômios de Legendre
#pragma endregion

void UnitTest::Test()
{
	//Test_Thread();
	Test1();
}

void UnitTest::RunTest(string test)
{
	if (test == "Test_Thread")
		Test_Thread();
	else if (test == "Test_Scatter2DIso")
		Test_Scatter2DIso();
	else if (test == "Test_Scatter2DAniso_ToG0_FromG0")
		Test_Scatter2DAniso_ToG0_FromG0();
	else if (test == "Test_Scatter2DAniso_ToG1_FromOthers")
		Test_Scatter2DAniso_ToG1_FromOthers();
}

#pragma region Test MathGL
//void CampoEscalar2D(mglGraph *gr)
//{
//	mglData a;
//	long n = 30, m = 30;
//	a.Create(n, m);
//	for (long j = 0; j<m; j++)	for (long i = 0; i<n; i++)
//	{
//		double x = i / (n - 1.), y = j / (m - 1.);
//		long i0 = i + n*j;
//		a.a[i0] = 0.6*sin(2 * M_PI*x)*sin(3 * M_PI*y) + 0.4*cos(3 * M_PI*x*y);		
//	}
//
//	//Adiciona o título
//	//gr->Title("Campo Escalar 2D");
//	
//	//Coloca o contorno e pontilhado ao redor da imagem
//	gr->Box();
//
//	//Plota a imagem na superfície de desenho
//	gr->Dens(a);
//}

//void TestMathGL()
//{
//	mglGraph* gr = new mglGraph();
//
//	//Define a largura e altura da superfície de desenho
//	gr->SetSize(600, 600);
//
//	//define a qualidade padrão de desenho
//	gr->SetQuality(MGL_DRAW_NORM);
//
//	//gr->VertexColor(false);
//	//gr->Compression(false);
//
//	//gr->DefaultPlotParam();
//
//	//limpa a superfície de desenho
//	gr->Clf();
//
//	CampoEscalar2D(gr);
//	
//	//Salva a superfície no arquivo de imagem
//	gr->WriteBMP("CampoEscalar2D.bmp");
//
//	delete gr;
//}
#pragma endregion

#pragma region Test_Thread
// A dummy function 
void foo(int Z)
{
	for (int i = 0; i < Z; i++) {
		cout << "[1] Thread using function pointer as callable\n";
	}
}

// A callable object 
class thread_obj {
public:
	void operator()(int x)
	{
		for (int i = 0; i < x; i++)
			cout << "[2] Thread using function object as  callable\n";
	}
};


void UnitTest::Test_Thread()
{
	cout << "Threads 1 and 2 and 3 operating independently" << endl;

	// This thread is launched by using  
	// function pointer as callable 
	thread th1(foo, 30);

	// This thread is launched by using 
	// function object as callable 
	thread th2(thread_obj(), 30);

	// Define a Lambda Expression 
	auto f = [](int x) {
		for (int i = 0; i < x; i++)
			cout << "[3] Thread using lambda expression as callable\n";
	};

	// This thread is launched by using  
	// lamda expression as callable 
	thread th3(f, 30);

	// Wait for the threads to finish 
	// Wait for thread t1 to finish 
	th1.join();

	// Wait for thread t2 to finish 
	th2.join();

	// Wait for thread t3 to finish 
	th3.join();

	system("pause");
}
#pragma endregion

void UnitTest::Test1()
{
	//Testes das classes Dimension<>
	double arr[64];
	for (int i=0; i < 64; i++) arr[i] = i+1;

	cout << "Array: ";
	for (int i=0; i < 27; i++) cout << arr[i] << " ";
	cout << endl;

	Dimension1<double> a1(3, arr);
	cout << "vec(0:2): " << a1(0) << " " << a1(1) << " " << a1(2) << endl;

	Dimension1<double> a2(3, arr+3);
	cout << "vec(3:5): " << a2(0) << " " << a2(1) << " " << a2(2) << endl;

	Dimension2<double> b1(3, 3, arr);
	cout << "mat(0:8): " << b1(0,0) << " " << b1(0,1) << " " << b1(0,2) << endl
		 << "          " << b1(1,0) << " " << b1(1,1) << " " << b1(1,2) << endl
		 << "          " << b1(2,0) << " " << b1(2,1) << " " << b1(2,2) << endl;

	Dimension2<double> b2(3, 3, arr+9);
	cout << "mat(9:17):" << b2(0,0) << " " << b2(0,1) << " " << b2(0,2) << endl
		 << "          " << b2(1,0) << " " << b2(1,1) << " " << b2(1,2) << endl
		 << "          " << b2(2,0) << " " << b2(2,1) << " " << b2(2,2) << endl;

	Dimension3<double> c1(3, 3, 3, arr);
	cout << "mat(3,3,3): " << endl;
	cout << "pag 0     : " << c1(0,0,0) << " " << c1(0,1,0) << " " << c1(0,2,0) << endl
		 << "            " << c1(1,0,0) << " " << c1(1,1,0) << " " << c1(1,2,0) << endl
		 << "            " << c1(2,0,0) << " " << c1(2,1,0) << " " << c1(2,2,0) << endl;
	cout << "pag 1     : " << c1(0,0,1) << " " << c1(0,1,1) << " " << c1(0,2,1) << endl
		 << "            " << c1(1,0,1) << " " << c1(1,1,1) << " " << c1(1,2,1) << endl
		 << "            " << c1(2,0,1) << " " << c1(2,1,1) << " " << c1(2,2,1) << endl;
	cout << "pag 2     : " << c1(0,0,2) << " " << c1(0,1,2) << " " << c1(0,2,2) << endl
		 << "            " << c1(1,0,2) << " " << c1(1,1,2) << " " << c1(1,2,2) << endl
		 << "            " << c1(2,0,2) << " " << c1(2,1,2) << " " << c1(2,2,2) << endl;

	Dimension4<double> d1(2, 2, 2, 2, arr);
	cout << "grid(2,2,2,2): " << endl
	     << "block 0,0    : " << d1(0,0,0,0) << " " << d1(0,1,0,0) << endl
	     << "             : " << d1(1,0,0,0) << " " << d1(1,1,0,0) << endl;
	cout << "block 1,0    : " << d1(0,0,1,0) << " " << d1(0,1,1,0) << endl
	     << "             : " << d1(1,0,1,0) << " " << d1(1,1,1,0) << endl;
	cout << "block 0,1    : " << d1(0,0,0,1) << " " << d1(0,1,0,1) << endl
	     << "             : " << d1(1,0,0,1) << " " << d1(1,1,0,1) << endl;
	cout << "block 1,1    : " << d1(0,0,1,1) << " " << d1(0,1,1,1) << endl
	     << "             : " << d1(1,0,1,1) << " " << d1(1,1,1,1) << endl;

	Dimension5<double> e1(2, 2, 2, 2, 2, arr);
	cout << "grid(2,2,2,2,2): " << endl
	     << "block 0,0 pag1 : " << e1(0,0,0,0,0) << " " << e1(0,1,0,0,0) << endl
	     << "               : " << e1(1,0,0,0,0) << " " << e1(1,1,0,0,0) << endl;
	cout << "block 0,0 pag2 : " << e1(0,0,0,0,1) << " " << e1(0,1,0,0,1) << endl
	     << "               : " << e1(1,0,0,0,1) << " " << e1(1,1,0,0,1) << endl;
	cout << "block 1,0 pag1 : " << e1(0,0,1,0,0) << " " << e1(0,1,1,0,0) << endl
	     << "               : " << e1(1,0,1,0,0) << " " << e1(1,1,1,0,0) << endl;
	cout << "block 1,0 pag2 : " << e1(0,0,1,0,1) << " " << e1(0,1,1,0,1) << endl
	     << "               : " << e1(1,0,1,0,1) << " " << e1(1,1,1,0,1) << endl;
	cout << "block 0,1 pag1 : " << e1(0,0,0,1,0) << " " << e1(0,1,0,1,0) << endl
	     << "               : " << e1(1,0,0,1,0) << " " << e1(1,1,0,1,0) << endl;
	cout << "block 0,1 pag2 : " << e1(0,0,0,1,1) << " " << e1(0,1,0,1,1) << endl
	     << "               : " << e1(1,0,0,1,1) << " " << e1(1,1,0,1,1) << endl;
	cout << "block 1,1 pag1 : " << e1(0,0,1,1,0) << " " << e1(0,1,1,1,0) << endl
	     << "               : " << e1(1,0,1,1,0) << " " << e1(1,1,1,1,0) << endl;
	cout << "block 1,1 pag2 : " << e1(0,0,1,1,1) << " " << e1(0,1,1,1,1) << endl
	     << "               : " << e1(1,0,1,1,1) << " " << e1(1,1,1,1,1) << endl;

	FileWriter::WriteTecplot3D("FluxoMedio", c1);

	FileWriter::WriteBMP("FluxoMedio", c1);
}

//Testa a função Scatter2DIso para um fluxo angular incidente valendo 120 
//gerando 12 fluxos angulares emergentes valendo 10
void UnitTest::Test_Scatter2DIso()
{
	#pragma region Inicialização do cenário de 12 fluxos angulares num ponto para um grupo
	ConfigReader reader;
	reader.OpenDictionary("entrada/test/config.txt");
	ReadMainConfig(reader);
	ReadDataConfig(reader);
	reader.Close();

	Initialize();
	InitScatter2D();

	int M = config.quadratura.ordenadas;
	int D = config.quadratura.direcoes;
	int G = config.NumGrupos;
	int m, q, j, i, g;
	#pragma endregion

	#pragma region Teste
	//descreve os 12 fluxos angularres para apenas um ponto e um grupo
	m = 0, i = 0; j = 0; g = 0;
	nx = 1;
	ny = 1;

	//redimensiona a malha de fluxos angulares
	psi.Resize(D, 4, nx, ny, 1); //centro
	psiV.Resize(D, 4, nx+1, ny, 1); //faces esq e dir
	psiH.Resize(D, 4, nx, ny+1, 1); //faces inf e sup

	//produz um fluxo angular central incidente valendo 120
	psiV(m, 0, 0, 0, g) = 120; //valor do fluxo incidente na face esq
	psiV(m, 0, 1, 0, g) = 120; //valor do fluxo incidente na face dir
	psiH(m, 0, 0, 0, g) = 120; //valor do fluxo incidente na face inf
	psiH(m, 0, 0, 1, g) = 120; //valor do fluxo incidente na face sup
	printGroupOrdinateRowCol(psiH, "Scatter2DIso.in.psiH");

	//produz uma seção de choque de absorção de 100%
	SigS0(0, 0, 0) = 1;

	//calcula os fluxos espalhados no centro, isotrópicamente nas 12 direções e 
	//multiplicados pela seção de choque total do grupo 0 para o grupo 0
	Scatter2DIso(0);

	//imprime os 12 fluxos angulares puros. deve ser igual a 120 / 12 = 10
	//pra cada direção
	printGroupOrdinateRowCol(psi, "Scatter2DIso.out.psiC");
	#pragma endregion

	#pragma region Verificação
	double expected = 10;
	double actual = 0;

	for (m = 0; m < M; m++)
	{
		actual = psi(m, 0, j, i, g);
		if (abs(actual - expected) >= 1e-6)
		{
			cout << "Failed: Expected(" << expected << ") Actual(" << actual
				<< ") at (m,0,j,i,g)=(" << m << "," << 0 << "," << j << "," << i << "," << g << ")" << endl;
			return;
		}
	}

	cout << "Test_Scatter2DIso: Success" << endl;
	#pragma endregion
}

//Testa a função Scatter2DAniso para um fluxo angular incidente valendo 120 
//gerando 12 fluxos angulares emergentes distintos que somandos valem 120
void UnitTest::Test_Scatter2DAniso_ToG0_FromG0()
{
	#pragma region Inicialização do cenário de 12 fluxos angulares num ponto para um grupo
	string inDir = "entrada/test";
	ConfigReader reader;
	reader.OpenDictionary(inDir + "/Test_Scatter2DAniso.txt");
	ReadMainConfig(reader);
	ReadDataConfig(reader);
	reader.Close();

	Initialize();
	InitScatter2D();

	int M = config.quadratura.ordenadas;
	int D = config.quadratura.direcoes;
	int G = config.NumGrupos;
	int m, q, j, i, g;
	#pragma endregion

	#pragma region Teste
	//descreve os 12 fluxos angularres para apenas um ponto e um grupo
	m = 0, i = 0; j = 0; g = 0;
	nx = 1;
	ny = 1;

	//redimensiona a malha de fluxos angulares
	psi.Resize(D, 4, ny, nx, 1); //centro
	psiV.Resize(D, 4, ny, nx+1, 1); //faces esq e dir
	psiH.Resize(D, 4, ny+1, nx, 1); //faces inf e sup

	//produz um fluxo angular central incidente valendo 120
	double intensidade = M*10;
	psiV(m, 0, 0, 0, g) = intensidade; //valor do fluxo incidente na face esq
	psiV(m, 0, 0, 1, g) = intensidade; //valor do fluxo incidente na face dir
	psiH(m, 0, 0, 0, g) = intensidade; //valor do fluxo incidente na face inf
	psiH(m, 0, 1, 0, g) = intensidade; //valor do fluxo incidente na face sup
	printGroupOrdinateRowCol(psiH, inDir + "/Scatter2DAniso.in.psiH");

	//produz uma seção de choque de absorção de 100%
	//SigS0(0, 0, 0) = 1;

	//calcula os fluxos espalhados no centro, anisotrópicamente nas 12 direções e 
	//multiplicados pela seção de choque total do grupo 0 para o grupo 0
	Scatter2D(0);

	//imprime os 12 fluxos angulares puros. deve ser igual a 120 / 12 = 10
	//pra cada direção
	printGroupOrdinateRowCol(psi, inDir + "/Scatter2DIso.out.psiC");
	#pragma endregion
}

void UnitTest::Test_Scatter2DAniso_ToG1_FromOthers()
{
#pragma region Inicialização do cenário de 12 fluxos angulares num ponto para um grupo
	string inDir = "entrada/test";
	ConfigReader reader;
	reader.OpenDictionary(inDir + "/Test_Scatter2DAniso.txt");
	ReadMainConfig(reader);
	ReadDataConfig(reader);
	reader.Close();

	Initialize();
	InitScatter2D();

	int M = config.quadratura.ordenadas;
	int D = config.quadratura.direcoes;
	int G = config.NumGrupos;
	int m, q, j, i, g;
#pragma endregion

#pragma region Teste
	//descreve os 12 fluxos angularres para apenas um ponto e um grupo
	m = 0, i = 0; j = 0; g = 0;
	nx = 1;
	ny = 1;

	//redimensiona a malha de fluxos angulares
	int Ng = 2;
	psi.Resize(D, 4, ny, nx, Ng); //centro
	psiV.Resize(D, 4, ny, nx + 1, Ng); //faces esq e dir
	psiH.Resize(D, 4, ny + 1, nx, Ng); //faces inf e sup

	//produz um fluxo angular central incidente valendo 120
	double intensidade = M * 10;
	for (int g = 0; g < Ng; g++) {
		psiV(m, 0, 0, 0, g) = intensidade; //valor do fluxo incidente na face esq
		psiV(m, 0, 0, 1, g) = intensidade; //valor do fluxo incidente na face dir
		psiH(m, 0, 0, 0, g) = intensidade; //valor do fluxo incidente na face inf
		psiH(m, 0, 1, 0, g) = intensidade; //valor do fluxo incidente na face sup
	}
	printGroupOrdinateRowCol(psiH, inDir + "/Scatter2DAniso.in.psiH");

	//produz uma seção de choque de absorção de 100%
	//SigS0(0, 0, 0) = 1;

	//calcula os fluxos espalhados no centro, anisotrópicamente nas 12 direções e 
	//multiplicados pela seção de choque total do grupo 0 para o grupo 0
	for (int g = 0; g < Ng; g++)
		Scatter2D(g);

	//imprime os 12 fluxos angulares puros. deve ser igual a 120 / 12 = 10
	//pra cada direção
	printGroupOrdinateRowCol(psi, inDir + "/Scatter2DIso.out.psiC");
#pragma endregion
}
