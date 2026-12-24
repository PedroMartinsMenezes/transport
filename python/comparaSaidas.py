# coding: utf-8
from filecmp import dircmp
import os
import subprocess
import sys
from exibeSurf import *
from exibeDose import *
from leResultado import *

def comparaSaidas(cenario):

    #diretórios de entrada e saída padrões
    inDir = "./Entrada/"
    outDir = "./Saida/" + cenario
    outDirReferencia = "./SaidaAnterior/" + cenario

    #arquivo de entrada padrão
    configFile = inDir + "Config.txt"

    #atualizamos o nome do arquivo de entrada e o nome do diretório de saída
    if len(cenario) > 0:
        #arquivo de entrada do cenário
        configFile = inDir + cenario + ".txt"

    #compara os resultados nas pastas de saída
    dcmp = dircmp(outDirReferencia, outDir)

    print("Comparando %s com %s" % (outDirReferencia, outDir))

    #exibe as diferenças das saídas caso existam
    if len(dcmp.left_only)==0 and len(dcmp.right_only)==0 and len(dcmp.diff_files)==0:
        print("Saídas idênticas")
    else:
        print("Saídas diferentes entre '%s' e '%s'" % (outDirReferencia, outDir))
        winMerge = None
        if os.path.exists("C:/Program Files (x86)/WinMerge"):
            winMerge = "C:/Program Files (x86)/WinMerge/WinMergeU.exe"
        elif os.path.exists("C:/Program Files/WinMerge"):
            winMerge = "C:/Program Files/WinMerge/WinMergeU.exe"
        
        if (winMerge != None):
            subprocess.run([winMerge, "-x", outDirReferencia, outDir])

if __name__ == "__main__":
    cenario = ""
    if len(sys.argv) > 1:
        cenario = sys.argv[1]
    comparaSaidas(cenario)






