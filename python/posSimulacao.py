# coding: utf-8
from filecmp import dircmp
import os
import subprocess
import sys
import shutil
import glob
import re
from exibeSurf import *
from exibeDose import *
from exibeMassa import *
from leResultado import *
from comparaSaidas import *

def posSimulacao(cenario, exibirSurf=True, exibirDose=True, comparar=True):
    

    #diretórios de entrada e saída padrões
    inDir = "./Entrada"
    outDir = "./Saida/"
    outDirReferencia = "./SaidaAnterior/"

    #atualizamos o nome do arquivo de entrada e o nome do diretório de saída
    if len(cenario) > 0:
        #arquivo de entrada do cenário
        configFile = inDir + "/" + cenario + ".txt"
        #diretório de saída do cenário
        outDir = outDir + cenario

    #se não informou o cenário, lemos do config principal
    if len(cenario) == 0:
        f = open(inDir + "/Config.txt", "r")
        linha = f.readline()
        match = re.match("Cenario\s*=\s*(\w+)", linha)
        cenario = match.group(1)
        f.close()

    #cria as pastas de saída casa não existam
    if not os.path.isdir(outDirReferencia):
        os.mkdir(outDirReferencia)
    outDirReferencia += cenario
    if not os.path.isdir(outDirReferencia):
        os.mkdir(outDirReferencia)

    #popula a pasta de SaidaAnterior caso esteja vazia
    if not os.listdir(outDirReferencia):
        for filename in glob.glob(os.path.join(outDir, '*.*')):
            shutil.copy(filename, outDirReferencia)

    #gera as imagens das saídas na pasta Fluxos
    print("")

    #lê os dados de saída
    resultado = leResultado(cenario)

    print("Fluxos min max: %f, %f" % (resultado['FluxoMin'], resultado['FluxoMax']))
    print("Doses min max: %f, %f" % (resultado['DoseMin'], resultado['DoseMax']))

    #exibe as figuras
    if exibirSurf:
        exibeSurf(cenario, resultado['FluxoMin'] , resultado['FluxoMax'])

    if exibirDose:
        exibeDose(cenario, resultado['DoseMin'] , resultado['DoseMax'])

    #exibeMassa = True
    #if exibeMassa:
    #    exibeMassa(cenario, 0, 2)

    if comparar:
        comparaSaidas(cenario);

    print("")

if __name__ == "__main__":
    cenario = ""
    if len(sys.argv) > 1:
        cenario = sys.argv[1]
    exibirSurf = True
    if len(sys.argv) > 2:
        exibirSurf = sys.argv[2] == "True"
    exibirDose = True
    if len(sys.argv) > 3:
        exibirDose = sys.argv[3] == "True"
    comparar = True
    if len(sys.argv) > 4:
        comparar = sys.argv[4] == "True"
    posSimulacao(cenario, exibirSurf, exibirDose, comparar)






