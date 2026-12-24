#pragma once

void logPSIV(int ii, double val, int i1, int i2, int i3, int i4, int i5);
void logPSIH(int ii, double val, int i1, int i2, int i3, int i4, int i5);

#define Log_Scatter \
print(zonas, "A01.IZL", ICountScatter); \
print(MacroNx, "A02.NMX", ICountScatter); \
print(MacroNy, "A03.NMY", ICountScatter); \
print(MacroStartX, "A04.MacroStartX", ICountScatter); \
print(MacroEndX, "A05.MacroEndX", ICountScatter); \
print(MicroEndX, "A06.MicroEndX", ICountScatter); \
print(MicroEndY, "A07.MicroEndY", ICountScatter); \
print(sinalX, "A08.sinalX", ICountScatter); \
print(sinalY, "A09.sinalY", ICountScatter); \
print(psiV, "A11.psiV", ICountScatter); \
print(mu, "A12.mu", ICountScatter); \
print(eta, "A13.eta", ICountScatter); \
print(SigS0, "A14.XS0", ICountScatter); \
print(SigS1, "A15.XS1", ICountScatter); \
print(SigS2, "A16.XS2", ICountScatter); \
print(SigS3, "A17.XS3", ICountScatter); \


#define Log_Sweep \
print(MicroHx, "B01.HX", ISweepCount); \
print(MicroHy, "B02.HY", ISweepCount); \
print(mu, "B03.mu", ISweepCount); \
print(eta, "B04.eta", ISweepCount); \
print(MacroStartX, "B05.MacroStartX", ISweepCount); \
print(MacroEndX, "B06.MacroEndX", ISweepCount); \
print(MicroEndX, "B07.MicroEndX", ISweepCount); \
print(MicroEndY, "B08.MicroEndY", ISweepCount); \
print(MacroNx, "B09.NMX", ISweepCount); \
print(MacroNy, "B10.NMY", ISweepCount); \
print(SigT, "B11.XST", ISweepCount); \
print(zonas, "B12.IZL", ISweepCount); \
print(psiH, "B16.psiH", ISweepCount); \
print(psiV, "B17.psiV", ISweepCount); \
print(sExt, "B19.sExt", ISweepCount); \

#define Log_Scatter \
print(zonas, "A01.IZL", ICountScatter); \
print(MacroNx, "A02.NMX", ICountScatter); \
print(MacroNy, "A03.NMY", ICountScatter); \
print(MacroStartX, "A04.MacroStartX", ICountScatter); \
print(MacroEndX, "A05.MacroEndX", ICountScatter); \
print(MicroEndX, "A06.MicroEndX", ICountScatter); \
print(MicroEndY, "A07.MicroEndY", ICountScatter); \
print(sinalX, "A08.sinalX", ICountScatter); \
print(sinalY, "A09.sinalY", ICountScatter); \
print(psiV, "A11.psiV", ICountScatter); \
print(mu, "A12.mu", ICountScatter); \
print(eta, "A13.eta", ICountScatter); \
print(SigS0, "A14.XS0", ICountScatter); \
print(SigS1, "A15.XS1", ICountScatter); \
print(SigS2, "A16.XS2", ICountScatter); \
print(SigS3, "A17.XS3", ICountScatter);





