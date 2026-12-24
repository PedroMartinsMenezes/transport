#pragma once
#include <istream>
#include <iomanip>
#include "Dimension.h"


std::ifstream openFile(char* path);

std::string trim(std::string& str);

int readInt(std::ifstream& stream);

double readDouble(std::ifstream& stream);

std::string readString(std::ifstream& stream);

double* leVetor(int& size);

void ReadDim1(std::ifstream& ifs, Dimension2<double>& arr, int i, int ja, int jb);
void ReadDim1(const char* path, Dimension2<double>& arr, int i, int ja, int jb);

//Preenche a coluna j da matriz, das linhas ia até ib
template <class T> void ReadDim2(std::ifstream& ifs, Dimension2<T>& arr, int j, int ia, int ib) {
	string input;
	for (int i = ia; i <= ib; i++) {
		for (;;) {
			ifs >> std::skipws >> input;
			if (ifs.fail())
				throw exception("stream.fail");
			if (input.size() == 0)
				continue;
			if (input[0] == '#') {
				getline(ifs, input);
				continue;
			}
			break;
		}
		std::stringstream sstream(input);
		double val;
		sstream >> val;		
		if (sstream.fail())
			exit(1);
		arr(i, j) = (T)val;
	}
}

void ReadDim2I(std::ifstream& ifs, Dimension2<int>& arr, bool flipY=false);
void ReadDim(std::ifstream& ifs, Dimension1<int>& arr, int ia, int ib);
void ReadDim(std::ifstream& ifs, Dimension1<double>& arr, int ia, int ib);

void ReadDim3(std::ifstream& ifs, Dimension3<double>& arr, int i, int j, int ka, int kb);
void ReadDim3(const char* path, Dimension3<double>& arr, int i, int ja, int jb, int ka, int kb);

template<class T> void printScalar(T& arr, char* path=0, int idx=1) {
	if (path == 0) {
		std::cout << arr << " " << std::endl;
	}
	else {
		char path2[80];
		if (idx > 1)
			sprintf(path2, "saida/%s-%d.txt", path, idx);
		else
			sprintf(path2, "saida/%s.txt", path);
		std::ofstream cout(path2);
		cout << std::setprecision(10);
		cout << arr << std::endl;
	}
}

template<class T> void printDim1(Dimension2<T>& arr, int i, int ja, int jb, char* path=0, int idx=1) {
	if (path == 0) {
		for (int j = ja; j <= jb; j++)
			std::cout << arr(i,j) << " ";
		std::cout << std::endl;
	}
	else {
		char path2[80];
		if (idx > 1)
			sprintf(path2, "saida/%s-%d.txt", path, idx);
		else
			sprintf(path2, "saida/%s.txt", path);
		std::ofstream cout(path2);
		cout << std::setprecision(10);
		for (int j = ja; j <= jb; j++)
			cout << arr(i,j) << std::endl;
	}
}

template<class T> void print(Dimension1<T>& arr, char* path=0, int idx=1) {
	if (path == 0) {
		for (int i1 = 0; i1 < arr.n1; i1++)
			std::cout << arr(i1) << std::endl;
	}
	else {
		char path2[80];
		if (idx > 1)
			sprintf(path2, "saida/%s-%d.txt", path, idx);
		else
			sprintf(path2, "saida/%s.txt", path);
		FILE* f = fopen(path2, "w");
		for (int i1 = 0; i1 < arr.n1; i1++)
			fprintf(f, "%14.10f;\n", (double)arr(i1));
		fclose(f);
	}
}

template<class T> void print(Dimension2<T>& arr, std::string path, int idx=1) {
	char path2[80];
	if (idx > 1)
		sprintf(path2, "%s-%d.txt", path.c_str(), idx);
	else
		sprintf(path2, "%s.txt", path.c_str());
	FILE* f = fopen(path2, "w");
	for (int i1 = 0; i1 < arr.n1; i1++) {
		for (int i2 = 0; i2 < arr.n2; i2++) {
			if (i2 + 1 < arr.n2)
				fprintf(f, "%14.10f%s", (double)arr(i1, i2), ";");
			else
				fprintf(f, "%14.10f%s", (double)arr(i1, i2), "");
		}
		if (i1 + 1 < arr.n1)
			fprintf(f, "\n");
	}
	fclose(f);
}

template<class T> void printMaterial(Dimension2<T>& arr, std::string path) {
	char path2[80];
	sprintf(path2, "%s.txt", path.c_str());
	FILE* f = fopen(path2, "w");
	for (int i = 0; i < arr.n1; i++) {
		for (int j = 0; j < arr.n2; j++) {
			char valor = arr(i, j) == 0 ? ' ' : (arr(i, j) == 1 ? 'o' : 'x');
			fprintf(f, "%c%s", valor, (j + 1 < arr.n2 ? "" : ""));
		}
		if (i + 1 < arr.n1) fprintf(f, "\n");
	}
	fclose(f);
}

template<class T> void printDose(Dimension3<T>& arr, int g, std::string path) {
	char path2[80];
	sprintf(path2, "%s.txt", path.c_str());
	FILE* f = fopen(path2, "w");
	for (int i = 0; i < arr.n1; i++) {
		for (int j = 0; j < arr.n2; j++) {
			char valor = arr(i, j, g) == 0 ? ' ' : 'x';
			fprintf(f, "%c%s", valor, (j + 1 < arr.n2 ? "" : ""));
		}
		if (i + 1 < arr.n1) fprintf(f, "\n");
	}
	fclose(f);
}

template<class T> void print(Dimension3<T>& arr, char* path=0, int idx=1) {
	if (path == 0) {
		for (int i3 = 0; i3 < arr.n3; i3++) {
			for (int i1 = 0; i1 < arr.n1; i1++) {
				for (int i2 = 0; i2 < arr.n2; i2++)
					std::cout << arr(i1,i2,i3) << ";";
				std::cout << std::endl;
			}
		}
	}
	else {
		char path2[80];
		if (idx > 1)
			sprintf(path2, "saida/%s-%d.txt", path, idx);
		else
			sprintf(path2, "saida/%s.txt", path);
		FILE* f = fopen(path2, "w");
		for (int i3 = 0; i3 < arr.n3; i3++) {
			for (int i1 = 0; i1 < arr.n1; i1++) {
				for (int i2 = 0; i2 < arr.n2; i2++)
					fprintf(f, "%14.10f%c", (double)arr(i1,i2,i3), (i2 + 1 < arr.n2 ? ';' : '\n'));
			}
		}
		fclose(f);
	}
}

template<class T> void print(Dimension4<T>& arr, char* path=0, int idx=1) {
	if (path == 0) {
		for (int i1 = 0; i1 < arr.n1; i1++) {
			for (int i4 = 0; i4 < arr.n4; i4++) {
				for (int i2 = 0; i2 < arr.n2; i2++) {
					for (int i3 = 0; i3 < arr.n3; i3++)
						std::cout << arr(i1,i2,i3,i4) << ";";
					std::cout << std::endl;
				}
			}
		}
	}
	else {
		char path2[80];
		if (idx > 1)
			sprintf(path2, "saida/%s-%d.txt", path, idx);
		else
			sprintf(path2, "saida/%s.txt", path);
		FILE* f = fopen(path2, "w");
		for (int i1 = 0; i1 < arr.n1; i1++) {
			for (int i4 = 0; i4 < arr.n4; i4++) {
				for (int i2 = 0; i2 < arr.n2; i2++) {
					for (int i3 = 0; i3 < arr.n3; i3++)
						fprintf(f, "%14.10f%c", (double)arr(i1,i2,i3,i4), (i3 + 1 < arr.n3 ? ';' : '\n'));
				}
			}
		}
		fclose(f);
	}
}

template<class T> void print(Dimension5<T>& arr, char* path=0, int idx=1) {
	if (path == 0) {
		for (int i1 = 0; i1 < arr.n1; i1++) {
			for (int i4 = 0; i4 < arr.n4; i4++) {
				for (int i5 = 0; i5 < arr.n5; i5++) {
					for (int i2 = 0; i2 < arr.n2; i2++) {
						for (int i3 = 0; i3 < arr.n3; i3++)
							std::cout << arr(i1,i2,i3,i4,i5) << ";";
						std::cout << std::endl;
					}
				}
			}
		}
	}
	else {
		char path2[80];
		if (idx > 1)
			sprintf(path2, "saida/%s-%d.txt", path, idx);
		else
			sprintf(path2, "saida/%s.txt", path);
		FILE* f = fopen(path2, "w");
		for (int i1 = 0; i1 < arr.n1; i1++) {
			for (int i4 = 0; i4 < arr.n4; i4++) {
				for (int i5 = 0; i5 < arr.n5; i5++) {
					for (int i2 = 0; i2 < arr.n2; i2++) {
						for (int i3 = 0; i3 < arr.n3; i3++)
							fprintf(f, "%14.10f%c", (double)arr(i1,i2,i3,i4,i5), (i3 + 1 < arr.n3 ? ';' : '\n'));						
					}
				}
			}
		}
		fclose(f);
	}
}
//sExt.Resize(M, 4, ny, nx, G);
template<class T> void printGroupOrdinateRowCol(Dimension5<T>& arr, std::string path, int idx = 1) {	
	char path2[80];
	if (idx > 1)
		sprintf(path2, "%s-%d.txt", path.c_str(), idx);
	else
		sprintf(path2, "%s.txt", path.c_str());
	FILE* f = fopen(path2, "w");
	for (int g = 0; g < arr.n5; g++) {
		for (int q = 0; q < arr.n2; q++) {
			for (int m = 0; m < arr.n1; m++) {
				for (int i = 0; i < arr.n3; i++) {
					for (int j = 0; j < arr.n4; j++)
						fprintf(f, "%14.10f%s", (double)arr(m, q, i, j, g), (j + 1 < arr.n4 ? ";" : ";\n"));
				}
			}
		}
	}
	fprintf(f, "\n");
	fclose(f);
	
}


//=============================================================================
template<class T> void printPhi(Dimension3<T>& arr, std::string path, int idx = 1) {
	//FLUXO(NTNX, NTNY, NG)
	char path2[80];
	if (idx > 1)
		sprintf(path2, "%s-%d.txt", path.c_str(), idx);
	else
		sprintf(path2, "%s.txt", path.c_str());
	FILE* f = fopen(path2, "w");
	for (int i3 = 0; i3 < arr.n3; i3++) {
		for (int i2 = 0; i2 < arr.n2; i2++) {
			for (int i1 = 0; i1 < arr.n1; i1++)
				fprintf(f, "%14.10f%c", (double)arr(i1, i2, i3), (i1 + 1 < arr.n1 ? ';' : '\n'));
		}
	}
	fclose(f);
}

template<class T> void printPhiIJG(Dimension3<T>& arr, std::string path) {
	char path2[80];
	sprintf(path2, "%s.txt", path.c_str());
	FILE* f = fopen(path2, "w");
	for (int i3 = 0; i3 < arr.n3; i3++) {
		for (int i1 = 0; i1 < arr.n1; i1++) {
			for (int i2 = 0; i2 < arr.n2; i2++)
				fprintf(f, "%14.10f%s", (double)arr(i1, i2, i3), (i2 + 1 < arr.n2 ? ";" : ";\n"));
		}
	}
	fclose(f);
}
template<class T> void printPsi(Dimension5<T>& arr, std::string path, int idx=1) {
	char path2[80];
	if (idx > 1)
		sprintf(path2, "saida/%s-%d.txt", path.c_str(), idx);
	else
		sprintf(path2, "saida/%s.txt", path.c_str());
	FILE* f = fopen(path2, "w");
	for (int i5 = 0; i5 < arr.n5; i5++) {//
		for (int i2 = 0; i2 < arr.n2; i2++) { //
			for (int i1 = 0; i1 < arr.n1; i1++) {//
				for (int i3 = 0; i3 < arr.n3; i3++) {//
					for (int i4 = 0; i4 < arr.n4; i4++)//
						fprintf(f, "%14.10f%c", (double)arr(i1,i2,i3,i4,i5), (i4 + 1 < arr.n4 ? ';' : '\n'));					
				}
			}
		}
	}
	fclose(f);
}
//=============================================================================

template<class T> void printDim1(Dimension3<T>& arr, int i, int j, int ka, int kb, char* path=0, int idx=1) {
	if (path == 0) {
		for (int k = ka; k <= kb; k++)
			std::cout << arr(i,j,k) << " ";
		std::cout << std::endl;
	}
	else {
		char path2[80];
		if (idx > 1)
			sprintf(path2, "saida/%s-%d.txt", path, idx);
		else
			sprintf(path2, "saida/%s.txt", path);
		std::ofstream cout(path2);
		cout << std::setprecision(10);
		for (int k = ka; k <= kb; k++)
			cout << arr(i,j,k) << std::endl;
	}
}
template<class T> void printDim1(Dimension4<T>& arr, int i, int j, int k, int la, int lb) {
	for (int l = la; l <= lb; l++)
		std::cout << arr(i,j,k,l) << " ";
	std::cout << std::endl;
}
template<class T> void printDim1(Dimension5<T>& arr, int i, int j, int k, int l, int ma, int mb) {
	for (int m = ma; m <= mb; m++)
		std::cout << arr(i,j,k,l,m) << " ";
	std::cout << std::endl;
}

//=============================================================================



