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
from exibeDiff import *
from exibeMassa import *
from leResultado import *
from comparaSaidas import *

def simulacao(cenario, exibirSurf=True, exibirDose=True, exibirDiff=True, comparar=False, r=None):

    FluxoMin = None if r is None else r["FluxoMin"]
    FluxoMax = None if r is None else r["FluxoMax"]
    DoseMin = None if r is None else r["DoseMin"]
    DoseMax = None if r is None else r["DoseMax"]

    #diretórios de entrada e saída padrões
    inDir = "./Entrada/"
    outDir = "./Saida/"
    outDirReferencia = "./SaidaAnterior/"

    #se não informou o cenário, lemos do config principal
    if len(cenario) == 0:
        f = open(inDir + "/Config.txt", "r")
        linha = f.readline()
        match = re.match("Cenario\s*=\s*(\w+)", linha)
        cenario = match.group(1)
        f.close()

    #cria as pastas de saída casa não existam
    if not os.path.isdir(inDir):
        os.mkdir(inDir)
    if not os.path.isdir(outDir):
        os.mkdir(outDir)
    outDir += cenario
    if not os.path.isdir(outDir):
        os.mkdir(outDir)

    if not os.path.isdir(outDirReferencia):
        os.mkdir(outDirReferencia)
    outDirReferencia += cenario
    if not os.path.isdir(outDirReferencia):
        os.mkdir(outDirReferencia)

    #atualizamos o nome do arquivo de entrada e o nome do diretório de saída
    if len(cenario) > 0:
        #arquivo de entrada do cenário
        configFile = inDir + cenario + ".txt"
    else:
        #arquivo de entrada padrão
        configFile = inDir + "Config.txt"

    print("-----------------------------------------------------------------------------")
    print("Cenário: %s" % cenario)
    print("Arquivo de entrada: %s" % configFile)
    print("Diretório de saída: %s" % outDir)

    #executa a simulação (transporte, dose e crescimento)
    try:
        p = subprocess.run(["Simulacao.exe", cenario])
    except KeyboardInterrupt:
        print("Processo interrompido")
        return

    #verifica se rodou com sucesso
    if p.returncode != 0:
        print("Falha no processamento da simulação")
        return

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
        exibeSurf(cenario, FluxoMin, FluxoMax)

    if exibirDose:
        exibeDose(cenario, DoseMin, DoseMax)

    if exibirDiff:
        exibeDiff(cenario, None, None)

    #exibeMassa = True
    #if exibeMassa:
    #    exibeMassa(cenario, 0, 2)

    if comparar:
        comparaSaidas(cenario);

    print("")
    return resultado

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
    exibirDiff = True
    if len(sys.argv) > 5:
        exibirDiff = sys.argv[5] == "True"
    simulacao(cenario, exibirSurf, exibirDose, exibirDiff, comparar)






