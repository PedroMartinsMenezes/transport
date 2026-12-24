#pragma once

enum TipoCalculo {
	TipoCalculoReal = 0,
	TipoCalculoAdjunto = 1
};

enum TipoProblema {
	TipoProblemaAutoValor = 0,
	TipoProblemaFonteFixa = 1
};

enum AccelChebyshev {
	AccelChebyshevOff = 0,
	AccelChebyshevOn = 1
};

enum TipoEspalhamento {
	EspalhamentoDeterministico = 0,
	EspalhamentoEstocastico = 1
};

enum TipoGeometriaTumor {
	GeometriaTumorRetangular = 0,
	GeometriaTumorCircular = 1,
	GeometriaTumorTriangular = 2
};

enum TipoGeometriaDominio {
	GeometriaDominioRetangular = 0,
	GeometriaDominioCircular = 1
};

enum TipoTecido {
	TecidoVacuo = 0,
	TecidoSadio = 1,
	TecidoTumoral = 2
};

