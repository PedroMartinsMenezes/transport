function salvaTabela(path, M, m, pag)
    fileID = fopen(path, "w");
    letras = ["A", "B", "C"];
    letra = letras(pag);
    g1 = 1 + (pag-1)*10; g2 = pag*10;
        
    fprintf(fileID, "\\begin{landscape}\n");
    fprintf(fileID, "\\begin{table}[]\n");
    fprintf(fileID, "\t\\resizebox{\\columnwidth}{!}{\n");
    fprintf(fileID, "\t\\begin{tabular}{l|l|l|l|l|l|l|l|l|l|l}\n");
    
    [rows,cols] = size(M);
    
    %cabeçalho ------------------------------------------------------------
    fprintf(fileID, "\t\t"); 
    for col = 0 : cols-1
        a = g1 + col;
        b = a;
        c = rows;
        fprintf(fileID, "& $g_{%2d} \\rightarrow g_{%2d:%2d}$", a, b, c);
        if (mod(col+1,3) == 0)
            fprintf(fileID, "\n\t\t"); 
        end
    end
    fprintf(fileID, " \\\\ \\hline\n"); 
    
    %corpo ----------------------------------------------------------------    
    for i = 1 : rows
        fprintf(fileID, "\t\t%2d", i);
        for col = 1 : cols
            if (M(i,col) == 0)
                fprintf(fileID, " & %.0f", M(i,col));
            else
                fprintf(fileID, " & %.8f", M(i,col));
            end
        end
        fprintf(fileID, " \\\\\n");
    end
    
    %rodapé ---------------------------------------------------------------
    fprintf(fileID, "\t\\end{tabular}}\n");
    fprintf(fileID, "\t\\caption{Componentes de $\\Sigma_{s%d}$ dos grupos %d a %d para os demais grupos (tecido sadio).}\n", m, g1, g2);    
    fprintf(fileID, "\t\\label{tab:tecido1SigmaS%d%c}\n", m, letra);
    fprintf(fileID, "\\end{table}\n");
    fprintf(fileID, "\\end{landscape}\n");

    fclose(fileID);    
end

