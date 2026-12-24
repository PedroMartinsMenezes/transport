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

def exibeDose(cenario, vmin=None, vmax=None):

    print('Produzindo as imagens de Dose do cenário: %s' % cenario)

    # Le o arquivo texto
    start = time.time()

    #copia a saída pra pasta do cenário


    #salvar na pasta Saida/Cenario<N>
    arquivo = "./Saida/" + cenario + "/dose.txt"

    print('Lendo: "%s"' % arquivo)
    encontrado = os.path.isfile(arquivo)

    if encontrado == False:
        print('Arquivo não encontrado: "%s"' % arquivo)
        sys.exit()

    #lê as doses escalares de cada grupo
    df = pd.read_csv(arquivo, sep=';', header=None)

    #remove a coluna extra
    (rows, cols) = df.shape
    if ((rows % cols) != 0):
        df = df[df.columns[:-1]]
        (rows, cols) = df.shape

    numGrupos = (int)(rows / cols)

    # Parametros de plotagem. colorMap(cm.plasma | cm.jet | cm.viridis). shading('flat' | 'gouraud')
    colorMap = cm.jet
    shading = 'flat'

    #salvar na pasta Fluxos/Cenario<N>
    outDir = "./Doses/"
    if not os.path.exists(outDir):
        os.mkdir(outDir)
    outDir += cenario
    if not os.path.exists(outDir):
        os.mkdir(outDir)

    
    start = time.time()

    ax = plt.gca()
    #ax = plt.axes()

    for i in range(0, numGrupos):
        plt.clf()
        dpi = 150
        # plt.figure(figsize=(600/dpi, 450/dpi), dpi=dpi)
        name = 'Dose-%02d' % (i + 1)
        figName = outDir + "/" + name + ".png"

        print("Gravando: %s" % figName)

        plt.title(name)
        ax.set_aspect('equal')

        rowBeg = (i) * cols
        rowEnd = (i + 1) * cols
        Z = df.iloc[rowBeg:rowEnd, :]

        plt.pcolormesh(Z, cmap=colorMap, shading=shading, vmin=vmin, vmax=vmax)
        plt.colorbar()

        plt.xlabel('x (cm)')
        plt.ylabel('y (cm)')
    
        plt.savefig(figName)

if __name__ == "__main__":
    cenario = ""
    vmin = None
    vmax = None
    if len(sys.argv) > 1:
        cenario = sys.argv[1]
    if len(sys.argv) > 2:
        vmin = sys.argv[2]
    if len(sys.argv) > 3:
        vmax = sys.argv[3]
    exibeDose(cenario, vmin, vmax)
