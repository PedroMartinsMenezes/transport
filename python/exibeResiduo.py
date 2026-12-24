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

def exibeResiduo(cenario):

    print('Produzindo a curva de resíduo do cenário: %s' % cenario)    

    #Abre o arquivo de resíduo
    arquivo = "./Saida/" + cenario + "/Residuo.csv"
    
    print('Lendo: "%s"' % arquivo)
    encontrado = os.path.isfile(arquivo)

    if encontrado == False:
        print('Arquivo não encontrado: "%s"' % arquivo)
        sys.exit()

    #criar a pasta saída em Residuo/Cenario<N>
    outDir = "./Residuo/"
    if not os.path.exists(outDir):
        os.mkdir(outDir)
    outDir += cenario
    if not os.path.exists(outDir):
        os.mkdir(outDir)

    #lê os valores do resíduo
    df = pd.read_csv(arquivo, sep='\t', header=None)
    residuos = df.values[0]

    iteracoes = np.arange(1, residuos.size+1)

    #cria a figura
    plt.title('Iterações x Resíduo (log)')
    plt.semilogy(iteracoes, residuos, 'b-o')
    plt.grid(True)
    #plt.show() #descomente para visualizar

    figName = outDir + "/Residuo.pdf"
    print("Salvando o arquivo: " + figName)

    plt.savefig(figName)


if __name__ == "__main__":
    cenario = ""
    if len(sys.argv) > 1:
        cenario = sys.argv[1]
    exibeResiduo(cenario)