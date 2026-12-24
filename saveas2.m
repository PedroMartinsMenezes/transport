function saveas2(handle, filename)
    dpi = 150;
    
    width = 600;
    height = 450;
    set(handle, 'PaperUnits', 'inches', 'PaperPosition', [0 0 width height] / dpi);
    print(handle, '-dpng', ['-r' num2str(dpi)], sprintf('%s.png', filename));
    
%     width = 600*1.2;
%     height = 450*1.2;
%     set(handle, 'PaperUnits', 'inches', 'PaperPosition', [0 0 width height] / dpi);
%     print(handle, '-dpng', ['-r' num2str(dpi)], sprintf('%s_ppt.png', filename));
end