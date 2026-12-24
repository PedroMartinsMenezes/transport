import numpy as np
import os
import sys
import pandas as pd
import matplotlib.pyplot as plt

sigT = [9.17251E-02, 9.61052E-02, 9.88736E-02, 1.02852E-01, 1.09436E-01, 1.18989E-01, 1.70175E-01, 2.04903E-01, 2.11220E-01, 2.45446E-01, 2.87447E-01, 3.91143E-01, 4.48530E-01, 6.51725E-01, 6.90551E-01, 9.08267E-01, 1.16367E+00, 1.31846E+00, 1.39216E+00, 1.41936E+00, 1.43488E+00, 1.43872E+00, 1.44194E+00, 1.44295E+00, 1.44426E+00, 1.44718E+00, 1.45422E+00, 1.47203E+00, 1.52708E+00, 2.02158E+00]

print('Seção de Choque Total para os 30 grupos de energia')
plt.plot(sigT, 'b-o')
#plt.axis([0, 6, 0, 20])
plt.show(block=False)
# save to file
plt.savefig("../../../Latex/figuras/Boro.SigmaA.120ppm.png")

arquivo1 = 'entrada/dados_homogeneos/SC_total_homog/Tecido1.XST.dat'
arquivo2 = 'entrada/Secoes_BCHNO/Sigma_T/Tecido2.XST.10ppm.dat'
arquivo3 = 'entrada/Secoes_BCHNO/Sigma_T/Tecido2.XST.120ppm.dat'

encontrado1 = os.path.isfile(arquivo1)
encontrado2 = os.path.isfile(arquivo2)
encontrado3 = os.path.isfile(arquivo3)

if encontrado1 == False:
    print('Arquivo não encontrado: "%s"' % encontrado1)
    sys.exit()
if encontrado2 == False:
    print('Arquivo não encontrado: "%s"' % encontrado2)
    sys.exit()
if encontrado3 == False:
    print('Arquivo não encontrado: "%s"' % encontrado3)
    sys.exit()

df1 = pd.read_csv(arquivo1, sep='\t', header=None)
sigT = df1.values[0]
sigT[0] = 2
print('Seção de Choque Total para os 30 grupos de energia')
plt.figure(1)
plt.plot(sigT, 'b-o')   
plt.axis([0, 6, 0, 20])
plt.show(block=False)

df2 = pd.read_csv(arquivo2, sep='\t', header=None)
sigT = df2.values[0]
sigT[15] = 2
print('Seção de Choque Total para os 30 grupos de energia')
plt.figure(2)
plt.plot(sigT, 'b-o')
#plt.axis([0, 6, 0, 20])
plt.show(block=False)

df3 = pd.read_csv(arquivo3, sep='\t', header=None)
sigT = df3.values[0]
sigT[29] = 2
print('Seção de Choque Total para os 30 grupos de energia')
plt.figure(3)
plt.plot(sigT, 'b-o')
#plt.axis([0, 6, 0, 20])
plt.show(block=False)

os.system("pause")