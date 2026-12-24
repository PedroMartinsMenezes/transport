# transport
Simulação Computacional do Transporte de Nêutrons 2D pelo Método DD

Este código foi desenvolvido na dissertação de mestrado [Simulação Computacional do Transporte de Nêutrons 2D pelo Método DD](Dissertacao.Pedro.Martins.Menezes.pdf), de Pedro Martins Menezes (Universidade Federal Fluminense, 2020). Ela apresenta a fundamentação teórica, os algoritmos e os resultados das simulações.

## Como rodar um cenário

**Requisitos:** Windows, Visual Studio 2022 com a carga de trabalho "Desenvolvimento para desktop com C++" (toolset v143) e, para as configurações Release e RelWithDebugInfo, um processador com AVX2.

1. **Compile.** Abra `Simulacao.sln` no Visual Studio, selecione `Release` e `x64` e compile a solução (Ctrl+Shift+B). Ou, no *Developer Command Prompt for VS 2022*, na pasta do projeto:

   ```
   msbuild Simulacao.sln /p:Configuration=Release /p:Platform=x64
   ```

   O executável é copiado para a raiz do projeto como `Simulacao.exe`.

2. **Escolha o cenário** em `entrada/config.txt`:

   ```
   Cenario = Cenario3
   ```

3. **Execute** a partir da raiz do projeto, pois os caminhos de entrada e saída são relativos a ela:

   ```
   .\Simulacao.exe
   ```

   Para rodar um cenário sem alterar o `config.txt`, passe o nome como argumento:

   ```
   .\Simulacao.exe Cenario3
   ```

4. **Veja os resultados** em `Saida/<cenário>/`. A pasta é criada automaticamente, e os arquivos de uma execução anterior são sobrescritos.

   | Arquivo | Conteúdo |
   |---|---|
   | `phi.txt` | Fluxo escalar |
   | `dose.txt` | Dose (se `CalcularDose = 1`) |
   | `Material.txt` | Mapa de materiais da malha |
   | `Residuo.csv` | Resíduo por iteração |
   | `resultado.txt` | Resumo em JSON: iterações, tempo, mínimos e máximos |

Os parâmetros de cada cenário ficam em `entrada/cenario<N>.txt`. Se o campo `RodarPython` desse arquivo estiver preenchido, o comando indicado é executado ao final da simulação; os scripts da pasta `python` exigem Python com numpy, pandas, matplotlib, seaborn e scipy.

## Cenários

| Cenário | OrdemQuadratura | OrdemEspalhamento | NumMateriais | Cabeçalho do arquivo |
|---|:---:|:---:|:---:|---|
| Cenario0 | 4 | 3 | 2 | Material: Tecido Equivalente (Sem Boro)<br>Ordenadas:<br>Tumor: |
| Cenario1 | 8 | 3 | 2 | Material: Tecido Equivalente (Sem Boro)<br>Ordenadas: 40, Dimensões: 120x120<br>Tumor: Sem tumor |
| Cenario2 | 8 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>Ordenadas: 40, Dimensões: 120x120<br>Tumor: Quadrado, Centralizado |
| Cenario3 | 8 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>Ordenadas: 40, Dimensões: 120x120<br>Tumor: Círculo, Centro |
| Cenario4 | 8 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>Ordenadas: 40, Dimensões: 120x120<br>Tumor: Círculo, Inferior |
| Cenario5 | 8 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>Ordenadas: 40, Dimensões: 120x120, Baixa Potencia<br>Tumor: Círculo, Esquerdo |
| Cenario6 | 8 | 0 | 2 | Material: Tecido Equivalente (Com Boro)<br>Ordenadas: 40, Dimensões: 120x120, Isotrópico<br>Tumor: Círculo, Centro |
| Cenario7 | 8 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>Ordenadas: 40, Dimensões: 120x120<br>Tumor: Círculo, Centro-Esquerdo |
| Cenario8 | 8 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>Ordenadas: 40, Dimensões: 120x120, Alta Potencia<br>Tumor: Círculo, Esquerdo |
| Cenario9 | 8 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>Ordenadas: 40, Dimensões: 120x120 |
| Cenario10 | 4 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>(I,J,M,G) = (120,120,12,30)<br>Tumor: Quadrado centralizado |
| Cenario11 | 4 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>(I,J,M,G) = (180,180,12,30)<br>Tumor: Quadrado centralizado |
| Cenario12 | 4 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>(I,J,M,G) = (240,240,12,30)<br>Tumor: Quadrado centralizado |
| Cenario13 | 4 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>(I,J,M,G) = (300,300,12,30)<br>Tumor: Quadrado centralizado |
| Cenario14 | 4 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>(I,J,M,G) = (360,360,12,30)<br>Tumor: Quadrado centralizado |
| Cenario15 | 6 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>(I,J,M,G) = (120,120,24,30)<br>Tumor: Quadrado centralizado |
| Cenario16 | 8 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>(I,J,M,G) = (120,120,40,30)<br>Tumor: Quadrado centralizado |
| Cenario17 | 16 | 3 | 2 | Material: Tecido Equivalente (Com Boro)<br>(I,J,M,G) = ( 90, 90,144,30)<br>Tumor: Quadrado centralizado |
