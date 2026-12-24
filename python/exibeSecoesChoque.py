from string import ascii_letters
import numpy as np
import pandas as pd
import seaborn as sns
import os
import time
import sys
import matplotlib.pyplot as plt
import matplotlib.cm as cm

def exibeSecoesChoque():
    #3.3 - Dados Experimentais
    print("Produzindo as imagens das seções de choque\n")

    exibeCurva("Seção de Choque $\Sigma_t$ (Sadio)", "entrada/dados_homogeneos/SC_total_homog/Tecido1.XST.dat", "../../../Latex/figuras/Tecido1.XST.png")
    exibeCurva("Seção de Choque $\Sigma_t$ (Tumor)", "entrada/Secoes_BCHNO/Sigma_T/Tecido2.XST.120ppm.dat", "../../../Latex/figuras/Tecido2.XST.120ppm.png")

    exibeCurva("Seção de Choque $\Sigma_a$ (Tumor)", "entrada/Secoes_Abs/Boro.SigmaA.120ppm.dat", "../../../Latex/figuras/Boro.SigmaA.120ppm.png")

    exibeMatriz("Seção de Choque $\Sigma_{s0}$ (Sadio)", "entrada/dados_homogeneos/Bloco_P0/Tecido1.XS0.dat", "../../../Latex/figuras/Tecido1.XS0.png")
    exibeMatriz("Seção de Choque $\Sigma_{s1}$ (Sadio)", "entrada/dados_homogeneos/Bloco_P1/Tecido1.XS1.dat", "../../../Latex/figuras/Tecido1.XS1.png")
    exibeMatriz("Seção de Choque $\Sigma_{s2}$ (Sadio)", "entrada/dados_homogeneos/Bloco_P2/Tecido1.XS2.dat", "../../../Latex/figuras/Tecido1.XS2.png")
    exibeMatriz("Seção de Choque $\Sigma_{s3}$ (Sadio)", "entrada/dados_homogeneos/Bloco_P3/Tecido1.XS3.dat", "../../../Latex/figuras/Tecido1.XS3.png")

    exibeMatriz("Seção de Choque $\Sigma_{s0}$ (Tumor)", "entrada/Secoes_BCHNO/Sigma_S0/Tecido2.XS0.120ppm.dat", "../../../Latex/figuras/Tecido2.XS0.120ppm.png")
    exibeMatriz("Seção de Choque $\Sigma_{s1}$ (Tumor)", "entrada/Secoes_BCHNO/Sigma_S1/Tecido2.XS1.120ppm.dat", "../../../Latex/figuras/Tecido2.XS1.120ppm.png")
    exibeMatriz("Seção de Choque $\Sigma_{s2}$ (Tumor)", "entrada/Secoes_BCHNO/Sigma_S2/Tecido2.XS2.120ppm.dat", "../../../Latex/figuras/Tecido2.XS2.120ppm.png")
    exibeMatriz("Seção de Choque $\Sigma_{s3}$ (Tumor)", "entrada/Secoes_BCHNO/Sigma_S3/Tecido2.XS3.120ppm.dat", "../../../Latex/figuras/Tecido2.XS3.120ppm.png")    

    print("\nFim\n")

def exibeCurva(titulo, entrada, saida):
    print('Lendo: "%s"' % entrada)
    encontrado = os.path.isfile(entrada)
    if encontrado == False:
        print('Arquivo não encontrado: "%s"' % entrada)
        sys.exit()

    df = pd.read_csv(entrada, sep='\t', header=None)

    sigT = df.values[0]

    plt.cla()
    plt.plot(sigT, 'b-o')
    #plt.show(block=False) #descomente para visualizar

    plt.title(titulo)
    plt.xlabel("Grupo g")
    plt.ylabel("Seção de Choque Macroscópica (cm$^{-1}$)")

    print('Gravando: "%s"' % saida)
    plt.savefig(saida)

def exibeMatriz(titulo, entrada, saida):
    print('Lendo: "%s"' % entrada)
    encontrado = os.path.isfile(entrada)
    if encontrado == False:
        print('Arquivo não encontrado: "%s"' % entrada)
        sys.exit()

    #lê os fluxos escalares de cada grupo
    df = pd.read_csv(entrada, sep='\t', header=None)

    #remove a coluna extra
    print('Gravando: "%s"' % saida)
    gravaImagemMatriz(df, titulo, saida)

def gravaImagemMatriz(d, titulo, filename):
    sns.set(style="white")

    # Set up the matplotlib figure
    f, ax = plt.subplots(figsize=(5, 5))

    # Generate a custom diverging colormap
    cmap = sns.diverging_palette(220, 10, as_cmap=True)

    # Draw the heatmap with the mask and correct aspect ratio
    sns_plot = sns.heatmap(d, cmap=cmap, center=0,
                square=True, linewidths=.5)

    plt.title(titulo)
    plt.xlabel("Grupo g")
    plt.ylabel("Grupo g'")
            
    # save to file
    fig = sns_plot.get_figure()
    fig.savefig(filename)


if __name__ == "__main__":
    exibeSecoesChoque()
