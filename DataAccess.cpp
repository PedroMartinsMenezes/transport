#include "DataAccess.h"
#include <string>
#include <sstream>
#include <fstream>
#include <iostream>
#include <istream>
#include <iomanip>
#include "Dimension.h"
using namespace std;

#pragma region Funções de IO

ifstream openFile(char* path)
{
	ifstream readStream;
	readStream.open(path);

	if (!readStream.is_open())
	{
		cout << "Falha ao abrir o arquivo '" << path << "'" << endl;
		exit(1);
	}
	return readStream;
}

string trim(std::string& str)
{
	if (str.size() == 0) return str;
	str.erase(0, str.find_first_not_of(' '));
	str.erase(str.find_last_not_of(' ') + 1);
	return str;
}
int readInt(std::ifstream& stream)
{
	string input;
	int dest = 0;

	if (!stream.is_open())
		throw exception("Arquivo esta fechado");

	for (;;) {
		stream >> std::skipws >> input;
		if (stream.fail())
			throw exception("stream.fail");

		if (input.size() == 0)
			continue;
		if (input[0] == '#') {
			getline(stream, input);
			continue;
		}

		break;
	}

	stringstream sstream(input);

	sstream >> dest;
	if (sstream.fail())
		throw exception("sstream.fail");
	if (sstream.bad())
		throw exception("sstream.bad");

	return dest;
}
double readDouble(std::ifstream& stream)
{
	string input;
	double dest = 0;

	if (!stream.is_open())
		throw exception("Arquivo esta fechado");

	for (;;) {
		stream >> std::skipws >> input;
		if (stream.fail())
			throw exception("stream.fail");

		if (input.size() == 0)
			continue;
		if (input[0] == '#') {
			getline(stream, input);
			continue;
		}

		break;
	}

	stringstream sstream(input);

	sstream >> dest;
	if (sstream.fail())
		throw exception("sstream.fail");
	if (sstream.bad())
		throw exception("sstream.bad");

	return dest;
}
string readString(std::ifstream& stream)
{
	string input;
	string dest;
	
	getline(stream, input);
	trim(input);
	stringstream sstream(input);
	sstream >> dest;
	if (!sstream.fail() && sstream.eof())
		exit(1);
	
	return dest;
}

double* leVetor(int& size)
{
	double* vetor = 0;
	size = 0;
	string line;
	double escalar = 0;

	getline(cin, line);
	stringstream stream(line);
	
	while (!stream.eof())
	{
		stream >> escalar;
		if (stream.fail())
		{			
			size = 0;
			break;
		}
		size++;
	}	
	if (size > 0)
	{
		vetor = new double[size];
                stream.clear();
		stream.str(line);
		int i = 0;
		while (!stream.eof())
			stream >> vetor[i++];
	}
	return vetor;
}
#pragma endregion

#pragma region Leituras de matrizes

//Preenche a linha da matriz, das colunas ja até jb
void ReadDim1(ifstream& ifs, Dimension2<double>& arr, int i, int ja, int jb) {
	string input;
	getline(ifs, input);
	trim(input);
	while (input.size() == 0 || input[0] == '#') {
		std::getline(ifs, input);
		trim(input);
	}
	stringstream sstream(input);

	for (int j = ja; j <= jb; j++) {
		double val;
		sstream >> val;
		arr(i, j) = val;

		if (sstream.fail())
			exit(1);
	}
}
void ReadDim1(const char* path, Dimension2<double>& arr, int i, int ja, int jb) {
	ifstream streamReader(path);
	if (!streamReader.is_open())
	{
		std::cout << "Falha ao abrir o arquivo '" << path << "'" << std::endl;
		exit(1);
	}
	ReadDim1(streamReader, arr, i, ja, jb);
	streamReader.close();
}

void ReadDim(ifstream& ifs, Dimension1<int>& arr, int ia, int ib) {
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
		int val;
		sstream >> val;
		if (sstream.fail())
			exit(1);
		arr(i) = val;
	}
}
void ReadDim(ifstream& ifs, Dimension1<double>& arr, int ia, int ib) {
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
		arr(i) = val;
	}
}

void ReadDim2I(ifstream& ifs, Dimension2<int>& arr, bool flipY) {
	string input;
	int iBeg = flipY ? arr.n1 - 1 : 0;
	int iEnd = flipY ? 0 : arr.n1 - 1;
	int iInc = flipY ? -1 : 1;

	for (int i = iBeg; i != iEnd; i+=iInc)
	{
		getline(ifs, input);
		trim(input);

		while (input.size() == 0 || input[0] == '#') {
			getline(ifs, input);
			trim(input);
		}
		stringstream sstream(input);
		for (int j = 0; j < arr.n2; j++) {
			double val;
			sstream >> val;
			arr(i, j) = val;

			if (sstream.fail())
				exit(1);
		}
	}
}

void ReadDim3(ifstream& ifs, Dimension3<double>& arr, int i, int j, int ka, int kb) {
	string input;
	getline(ifs, input);
	trim(input);

	while (input.size() == 0 || input[0] == '#') {
		getline(ifs, input);
		trim(input);
	}
	stringstream sstream(input);

	for (int k = ka; k <= kb; k++) {
		double val;
		sstream >> val;
		arr(i, j, k) = val;

		if (sstream.fail())
			exit(1);
	}
}
void ReadDim3(const char* path, Dimension3<double>& arr, int i, int ja, int jb, int ka, int kb) {
	ifstream streamReader(path);
	if (!streamReader.is_open())
	{
		std::cout << "Falha ao abrir o arquivo '" << path << "'" << std::endl;
		exit(1);
	}
	for (int j = ja; j <= jb; j++)
		ReadDim3(streamReader, arr, i, j, ka, kb);
	streamReader.close();
}

#pragma endregion


