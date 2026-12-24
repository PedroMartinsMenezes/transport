# coding: utf-8
from filecmp import dircmp
import os
import subprocess
import sys
from exibeSurf import *

def simulacao(cenario):

    inDir = "./Entrada"
    outDir = "./Saida/"
    outDirReferencia = "./Saida/"

    configFile = inDir + "/Config.txt"

    #lemos o cenário de simulação
    #cenario = ""
    #if len(sys.argv) > 1:
    #    cenario = sys.argv[1]

    #atualizamos o nome do arquivo de entrada e o nome do diretório de saída
    if len(cenario) > 0:
        configFile = inDir + "/" + cenario + ".txt"
        outDir = outDir + cenario

    print("Cenário: %s" % cenario)
    print("Arquivo de entrada: %s" % configFile)
    print("Diretório de saída: %s" % outDir)

    #limpa a pasta de saída
    if os.path.isdir(outDir):
        filelist = [ f for f in os.listdir(outDir) ]
        for f in filelist:
            os.remove(os.path.join(outDir, f))

    #executa a simulação (transporte, dose e crescimento)
    p = subprocess.run(["Release/KEFSNXYP5++.exe", configFile, cenario])

    if p.returncode != 0:
        print("Falha no processamento da simulação")
        return

    #gera as imagens das saídas
    exibeSurf(cenario)

    #compara os resultados nas pastas de saída
    dcmp = dircmp(outDirReferencia, outDir)

    #exibe as diferenças das saídas caso existam
    #if len(dcmp.diff_files) > 0:
	    #exibe as diferencas
    #    print("Saídas diferentes entre '%s' e '%s'" % (outDirReferencia, outDir))
    #    subprocess.run(["C:/Program Files (x86)/WinMerge/WinMergeU.exe", "-x", outDirReferencia, outDir])
    #else:
    #	print("Saídas idênticas")

if __name__ == "__main__":
    cenario = ""
    if len(sys.argv) > 1:
        cenario = sys.argv[1]
    compara(cenario)






