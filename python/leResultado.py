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
import math
import matplotlib.cm as cm
import pandas as pd
import matplotlib.pyplot as plt
import sys
import json
from leFluxoEscalar import *
from leDoses import *

class Resultado:
    Cenario = ""
    Grade = None
    Grupos = 0
    Direcoes = 0

def leResultado(cenario):

    print('Lendo os resultados do cenário: %s' % cenario)

    # lendo o arquivo de resultado
    arquivo = "./Saida/" + cenario + "/resultado.txt"

    print('Lendo: "%s"' % arquivo)
    encontrado = os.path.isfile(arquivo)

    if encontrado == False:
        print('Arquivo não encontrado: "%s"' % arquivo)
        sys.exit()

    # abre o arquivo de resultado
    with open(arquivo) as json_file:
        data = json.load(json_file)
        resultado = {
            'Cenario': data["Cenario"], 
            'Grade': data["Grade"], 
            'Grupos': data["Grupos"], 
            'Direcoes': data["Direcoes"],
            'Isotropico': data["Isotropico"],
            'Potencia': data["Potencia"],
            'Potencia': data["Potencia"],
            'FluxoMin': data["FluxoMin"],
            'FluxoMax': data["FluxoMax"],
            'DoseMin': data["DoseMin"],
            'DoseMax': data["DoseMax"],
            'FluxoNegativo': data["FluxoNegativo"]
            }

    numGrupos = resultado['Grupos']

    # abre o arquivo de fluxo escalar pra pegar o FluxoMin e FluxoMax
    #fluxos = leFluxoEscalar(cenario)
    #FluxoMin = math.inf
    #FluxoMax = -math.inf

    #for i in range(0, numGrupos):
    #    fluxoEscalar = fluxos[i]
    #    groupVmin = fluxoEscalar.min()
    #    groupVmax = fluxoEscalar.max()
    #    FluxoMin = groupVmin if groupVmin < FluxoMin else FluxoMin
    #    FluxoMax = groupVmax if groupVmax > FluxoMax else FluxoMax

    #resultado['FluxoMin'] = FluxoMin
    #resultado['FluxoMax'] = FluxoMax

    # abre o arquivo de dose pra pegar o DoseMin e DoseMax
    #doses = leDoses(cenario)
    #DoseMin = math.inf
    #DoseMax = -math.inf

    #for i in range(0, numGrupos):
    #    dose = doses[i]
    #    groupVmin = dose.min()
    #    groupVmax = dose.max()
    #    DoseMin = groupVmin if groupVmin < DoseMin else DoseMin
    #    DoseMax = groupVmax if groupVmax > DoseMax else DoseMax

    #resultado['DoseMin'] = DoseMin
    #resultado['DoseMax'] = DoseMax

    return resultado

if __name__ == "__main__":
    cenario = ""
    if len(sys.argv) > 1:
        cenario = sys.argv[1]
    leResultado(cenario)
