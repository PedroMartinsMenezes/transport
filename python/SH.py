# coding: utf-8
import sys
import matplotlib.pyplot as plt
from matplotlib import cm, colors
from mpl_toolkits.mplot3d import Axes3D
import numpy as np
from scipy.special import sph_harm

def SH(l=0, m=0):
    N = 100
    # coordenadas esféricas da esfera unitária (polar=phi, azimut=theta)
    phi = np.linspace(0, np.pi, N)
    theta = np.linspace(0, 2*np.pi, N)
    phi, theta = np.meshgrid(phi, theta)  
    
    # coordenadas cartesianas da esfera unitária
    x = np.sin(phi) * np.cos(theta)
    y = np.sin(phi) * np.sin(theta)
    z = np.cos(phi)

    # calcula o esférico harmônico real Y(l,m) para theta,phi
    if l==0 and m==0:
      fcolors = np.ones((N,N))
    else:
      fcolors = sph_harm(m, l, theta, phi).real
    
    # normaliza os valores entre 0 e 1
    fmax, fmin = fcolors.max(), fcolors.min()
    
    if (fmin != fmax):
      fcolors = (fcolors - fmin)/(fmax - fmin)   
    
    # cria figura com proporção fixa
    fig = plt.figure(figsize = plt.figaspect(1.))

    ax = fig.add_subplot(111, projection='3d')
    
    # https://matplotlib.org/examples/color/colormaps_reference.html
    colors = facecolors = cm.seismic(fcolors)
    
    # plota a esfera
    ax.plot_surface(x, y, z,  rstride=1, cstride=1, facecolors=cm.seismic(fcolors))
    
    # oculta a grade
    ax.set_axis_off()
    
    #exibe a figura
    plt.show()


if __name__ == "__main__":
    l, m = 1, 0

    if len(sys.argv) > 1:
        m = int(sys.argv[1])

    if len(sys.argv) > 2:
        l = int(sys.argv[2])
   
    SH(l, m)
