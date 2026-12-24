function exibeLine(fig, mat, tit, lx, ly)
    figure(fig);
    plot(mat);
    %view(2); 
    %axis equal tight;
    title(tit);
    %shading flat;    
    xlabel(lx);
    ylabel(ly); 
    box on; 
end