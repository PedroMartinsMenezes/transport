#include "QuadratureSn.h"
#include <cstdlib>
#include <cstdio>
#include <vector>

QuadratureSn::QuadratureSn()
{
	ordenadas = 0;
	direcoes = 0;
}

QuadratureSn::QuadratureSn(int ordem)
{
	ordenadas = 0;
	direcoes = 0;

	if (ordem < 0)
	{
		ordenadas = -ordem;
		direcoes = -ordem / 4;
		return;
	}
	else
	{
		int N = ordem;
		ordenadas = N * (N + 2) / 2;
		direcoes = ordenadas / 4;
	}
}
