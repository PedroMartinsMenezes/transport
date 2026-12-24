# coding: utf-8
from simulacao import *

def simulacoes(cenario, exibirSurf=True, exibirDose=True, exibirDiff=False, comparar=True):
    r = None
    # Homogêneo
    #r = simulacao("Cenario1", exibirSurf, exibirDose, exibirDiff, False, r)
    # Tumor: Quadrado, Centralizado
    #r = simulacao("Cenario2", exibirSurf, exibirDose, exibirDiff, False, r)
    # Tumor: Círculo, Centro
    r = simulacao("Cenario3", exibirSurf, exibirDose, exibirDiff, False, r)
    # Tumor: Círculo, Inferior
    #r = simulacao("Cenario4", exibirSurf, exibirDose, exibirDiff, False, r)
    # Tumor: Círculo, Centro
    #r = simulacao("Cenario6", exibirSurf, exibirDose, exibirDiff, False)
    # Tumor: Círculo, Centro-Esquerdo
    #r = simulacao("Cenario7", exibirSurf, exibirDose, exibirDiff, False)
    # Tumor: Círculo, Esquerdo (alto e baixa potência)
    #r = simulacao("Cenario8", exibirSurf, exibirDose, False, False, r)
    #r = simulacao("Cenario5", exibirSurf, exibirDose, False, False, r)
    
    # Comparação entre F77 e C++
    #r = simulacao("Cenario10", exibirSurf, exibirDose, exibirDiff, False, r)
    #r = simulacao("Cenario11", exibirSurf, exibirDose, exibirDiff, False, r)
    #r = simulacao("Cenario12", exibirSurf, exibirDose, exibirDiff, False, r)
    #r = simulacao("Cenario13", exibirSurf, exibirDose, exibirDiff, False, r)
    #r = simulacao("Cenario14", exibirSurf, exibirDose, exibirDiff, False, r)
    #r = simulacao("Cenario15", exibirSurf, exibirDose, exibirDiff, False, r)
    #r = simulacao("Cenario16", exibirSurf, exibirDose, exibirDiff, False, r)
    #r = simulacao("Cenario17", exibirSurf, exibirDose, exibirDiff, False, r)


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
    simulacoes(cenario, exibirSurf, exibirDose, exibirDiff, comparar)
