#include "ConfigReader.h"
#include <string>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <unordered_map>
#include "DataAccess.h"
using namespace std;


ConfigReader::ConfigReader()
{
	//construtor
}


ConfigReader::~ConfigReader()
{
	Close();
}


void ConfigReader::Open(std::string path)
{
	if (readStream.is_open())
		throw exception("Stream already opened");
	readStream.open(path);
	if (! readStream.is_open()) {
		string msg = "Stream failed to open '" + path;
		throw exception(msg.c_str());
	}
}

void ConfigReader::OpenDictionary(std::string path)
{
	if (readStream.is_open())
		throw exception("Stream already opened");
	readStream.open(path);
	if (! readStream.is_open()) {
		string msg = "Stream failed to open '" + path;
		throw exception(msg.c_str());
	}

	string input;
	int linha = 0;
	stringstream errorMsg;

	while (!readStream.eof())
	{
		linha++;
		getline(readStream, input);
		if (readStream.fail())
			throw exception("stream.fail");
		trim(input);
		if (input.size() == 0 || input[0] == '#')
			continue;

		stringstream sstream(input);
		string key, equalOperator, value;

		sstream >> key >> equalOperator;

		if (sstream.fail() || sstream.bad())
		{
			errorMsg << "Sintaxe incorreta na linha " << linha;
			throw exception(errorMsg.str().c_str());
		}

		size_t pos = input.find(equalOperator);
		if (pos != string::npos)
		{
			value = input.substr(pos + 1);
			trim(value);
		}

		config[key] = value;
	}

	if (readStream.is_open())
		readStream.close();
}

void ConfigReader::Close()
{
	if (readStream.is_open())
		readStream.close();
}

int ConfigReader::readInt()
{
	string input;
	int dest = 0;

	if (! readStream.is_open())
		throw exception("Arquivo esta fechado");
	
	for (;;) {
		getline(readStream, input);
		if (readStream.fail())
			throw exception("stream.fail");

		trim(input);
		if (input.size() == 0 || input[0] == '#')
			continue;
		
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

//TODO:  Usar try catch e logar a falha
int ConfigReader::readInt(string name)
{
	int dest = 0;
	if (config.find(name) == config.end())
		return dest;
	string input = config[name];
	if (input.size() == 0)
		return dest;
	stringstream sstream(input);
	sstream >> dest;
	if (sstream.fail())
		throw exception("sstream.fail");
	if (sstream.bad())
		throw exception("sstream.bad");
	return dest;
}

double ConfigReader::readDouble(string name)
{
	string input = config[name];
	double dest = 0;

	stringstream sstream(input);
	sstream >> dest;
	if (sstream.fail())
		throw exception("sstream.fail");
	if (sstream.bad())
		throw exception("sstream.bad");

	return dest;
}

string ConfigReader::readString()
{
	string input;
	string dest;

	if (! readStream.is_open())
		throw exception("Arquivo esta fechado");
	
	for (;;) {
		getline(readStream, input);
		if (readStream.fail())
			throw exception("stream.fail");
		if (readStream.eof())
			throw exception("stream.eof");

		trim(input);
		if (input.size() == 0 || input[0] == '#')
			continue;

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

string ConfigReader::readString(string name)
{
	string input = config[name];
	
	return input;
}