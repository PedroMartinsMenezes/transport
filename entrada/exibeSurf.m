function exibeSurf(fig, mat, tit, lx, ly)
    figure(fig);
    surf(mat);
    view(2); 
    axis equal tight;
    title(tit);
    shading flat;
    colorbar; 
    xlabel(lx); 
    ylabel(ly); 
    box on; 
end