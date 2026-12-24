import os
import shutil

outDir = "../../../Latex/figuras/Resultado"
if not os.path.exists(outDir):
    os.mkdir(outDir)

sourceFluxo = "Fluxos/Cenario<>/Fluxo-28.png"
destFluxo = "../../../Latex/figuras/Resultado/Compara-<>-FluxoCPP.png"

sourceDiff = "Diff/Cenario<>/Diff-28.png"
destDiff = "../../../Latex/figuras/Resultado/Compara-<>-Diff.png"

sourceResiduo = "Residuo/Cenario<>/Residuo.pdf"
destResiduo = "../../../Latex/figuras/Resultado/Compara-<>-Residuo.pdf"

sourceFluxoF77 = "../Refatorado1/Fluxos/Cenario<>/Fluxo-28.png"
destFluxoF77 = "../../../Latex/figuras/Resultado/Compara-<>-FluxoF77.png"

lista = [2] #10,11,12,13,14,15,16,17]

for i in lista:
    shutil.copy(sourceFluxo.replace("<>", str(i)), destFluxo.replace("<>", str(i)))
    #shutil.copy(sourceDiff.replace("<>", str(i)), destDiff.replace("<>", str(i)))
    #shutil.copy(sourceResiduo.replace("<>", str(i)), destResiduo.replace("<>", str(i)))
    #shutil.copy(sourceFluxoF77.replace("<>", str(i)), destFluxoF77.replace("<>", str(i)))
