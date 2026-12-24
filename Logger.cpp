#include "Logger.h"
#include <stdio.h>


void logPSIV(int ii, double val, int i1, int i2, int i3, int i4, int i5)
{
	static FILE* f = fopen("saida/PSIV.log", "w");
	if (val != 0) {
		fprintf(f, "%2d[%3d%3d%3d%3d%3d] PSIV: %14.10f\n",ii,i1+1,i2+1,i3+1,i4+1,i5+1,val);
		fflush(f);
	}
}

void logPSIH(int ii, double val, int i1, int i2, int i3, int i4, int i5)
{
	static FILE* f = fopen("saida/PSIH.log", "w");
	if (val != 0) {
		fprintf(f, "%2d[%3d%3d%3d%3d%3d] PSIH: %14.10f\n",ii,i1+1,i2+1,i3+1,i4+1,i5+1,val);
		fflush(f);
	}
}

