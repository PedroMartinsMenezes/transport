# coding: utf-8
# Executa o Python para gerar as imagens dos fluxos escalares
# Para funcionar instale o Python e adicione no PATH os caminhos:
#	C:\Python27;C:\Python27\Scripts;
#	depois rode pela linha de comando: python exibeSurf.py
# Caso falte alguma biblioteca, instale com o PIP:
#	pip install numpy
#	pip install time
#	pip install matplotlib
#	pip install pandas
import numpy as np
import os
import time
import matplotlib.cm as cm
import pandas as pd
import matplotlib.pyplot as plt
import sys
import json

def leFluxoEscalar(cenario):

    print('Lendo o fluxo escalar (phi): %s' % cenario)

    # Le o arquivo texto
    start = time.time()

    # lendo o arquivo de resultado
    arquivo = "./Saida/" + cenario + "/phi.txt"

    print('Lendo: "%s"' % arquivo)
    encontrado = os.path.isfile(arquivo)

    if encontrado == False:
        print('Arquivo não encontrado: "%s"' % arquivo)
        sys.exit()

    df = pd.read_csv(arquivo, sep=';', header=None)

    end = time.time()
    elapsed = end - start
    #print('Tempo(s): %f\n' % elapsed)

    (rows, cols) = df.shape
    if ((rows % cols) != 0):
        cols = cols - 1
    numGrupos = (int)(rows / cols)

    fluxos = [None] * numGrupos

    numpy_matrix = df.values

    for i in range(0, numGrupos):
        rowBeg = (i) * cols
        rowEnd = (i + 1) * cols
        fluxos[i] = numpy_matrix[rowBeg:rowEnd, 0:cols]

    return fluxos

if __name__ == "__main__":
    cenario = ""
    if len(sys.argv) > 1:
        cenario = sys.argv[1]    
    leFluxoEscalar(cenario)
