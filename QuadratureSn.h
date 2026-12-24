#pragma once
#include <vector>

class QuadratureSn
{
public:
	QuadratureSn();
	QuadratureSn(int ordem);
	
	//numero de direções de espalhamento
	int ordenadas;

	//numero de direções de espalhamento por quadrante
	int direcoes;

private:
	std::vector<double> mu;
	std::vector<double> eta;
	std::vector<double> w;
};