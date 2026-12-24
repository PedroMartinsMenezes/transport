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

def exibeDiff(cenario, vmin=None, vmax=None):

    print('Produzindo as imagens de diferença do cenário: %s' % cenario)

    #Abre o fluxo do C++ ------------------------------------------------------
    arquivo = "./Saida/" + cenario + "/phi.txt"
    
    print('Lendo: "%s"' % arquivo)
    encontrado = os.path.isfile(arquivo)

    if encontrado == False:
        print('Arquivo não encontrado: "%s"' % arquivo)
        sys.exit()

    #lê os fluxos escalares de cada grupo
    df = pd.read_csv(arquivo, sep=';', header=None)

    #remove a coluna extra
    (rows, cols) = df.shape
    if ((rows % cols) != 0):
        df = df[df.columns[:-1]]
        (rows, cols) = df.shape

    numGrupos = (int)(rows / cols)
    #Abre o fluxo do C++ ------------------------------------------------------

    #Abre o fluxo do F77 ------------------------------------------------------
    arquivo2 = "../Refatorado1/Saida/" + cenario + "/phi.txt"

    print('Lendo: "%s"' % arquivo2)
    encontrado2 = os.path.isfile(arquivo2)

    if encontrado2 == False:
        print('Arquivo não encontrado: "%s"' % arquivo2)
        sys.exit()

    #lê os fluxos escalares de cada grupo
    df2 = pd.read_csv(arquivo2, sep=';', header=None)

    #remove a coluna extra
    (rows2, cols2) = df2.shape
    if ((rows2 % cols2) != 0):
        df2 = df2[df2.columns[:-1]]
        (rows2, cols2) = df2.shape

    numGrupos2 = (int)(rows2 / cols2)

    #Verifica se os fluxos do C++ e F77 tem mesmas dimensões ------------------
    if (rows != rows2) or (cols != cols2) or (numGrupos != numGrupos2):
        print('Dimensões diferentes entre os arquivos. Saindo.')
        sys.exit()

    matrix1 = df.to_numpy()
    matrix2 = df2.to_numpy()
    matrixDiff = abs(matrix1 - matrix2)

    vmin = matrixDiff.min()
    vmax = matrixDiff.max()

    #se os valores mínimos e máximos são idênticos a V então será criada uma
    #barra de cores no intervalo (V - 0.01) até (V + 0.01) fazendo com que
    #o valor de V fique com a cor verde. para evitar isso, criamos uma barra
    #de cores no intervalo (V) até (V + 1E-6) de modo a criar uma imagem azul.
    if (vmin == vmax):
        vmax = vmin + 1E-6

    #--------------------------------------------------------------------------
    # Parametros de plotagem. colorMap(cm.plasma | cm.jet | cm.viridis). shading('flat' | 'gouraud')
    colorMap = cm.jet
    shading = 'flat'

    #salvar na pasta Fluxos/Cenario<N>
    outDir = "./Diff/"
    if not os.path.exists(outDir):
        os.mkdir(outDir)
    outDir += cenario
    if not os.path.exists(outDir):
        os.mkdir(outDir)

    ax = plt.gca()
    #ax = plt.axes()

    for i in range(0, numGrupos):
        plt.clf()
        dpi = 150
        # plt.figure(figsize=(600/dpi, 450/dpi), dpi=dpi)
        name = 'Diff-%02d' % (i + 1)
        figName = outDir + "/" + name + ".png"

        print("Gravando: %s" % figName)

        plt.title(name)
        ax.set_aspect('equal')

        rowBeg = (i) * cols
        rowEnd = (i + 1) * cols
        Z = matrixDiff[rowBeg:rowEnd, :]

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
    exibeSurf(cenario, vmin, vmax)
