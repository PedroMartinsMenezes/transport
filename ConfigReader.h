#pragma once
#include <string>
#include <fstream>
#include <unordered_map>

//Leitor do arquivo de configuração da aplicação
class ConfigReader
{
public:
	ConfigReader();
	~ConfigReader();

	void Open(std::string path);
	void OpenDictionary(std::string path);
	void Close();

	int readInt();
	int readInt(std::string name);
	double readDouble(std::string name);

	std::string readString();
	std::string readString(std::string name);

private:
	std::ifstream readStream;
	std::unordered_map<std::string, std::string> config;
};


