#pragma once
#include <string>
#include "Dimension.h"

class FileWriter
{
public:
	FileWriter();
	~FileWriter();

	static void WriteTecplot2D(std::string filename, Dimension3<double>& data);
	static void WriteTecplot3D(std::string filename, Dimension3<double>& data);
	static void WriteVTK(std::string filename, Dimension3<double>& data);
	static void WriteBMP(std::string filename, Dimension3<double>& data);
};

