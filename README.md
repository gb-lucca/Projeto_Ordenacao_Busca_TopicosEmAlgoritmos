# Resumo do Projeto

## Visao geral

Este projeto implementa um microssistema em C++ para analisar algoritmos de ordenacao e busca usando uma base de dados real. A base escolhida foi o arquivo `MICRODADOS_ENEM_2019.csv`, com registros do ENEM 2019.

O objetivo e carregar os dados para a memoria, separar subconjuntos de tamanhos diferentes e medir o comportamento dos algoritmos conforme a quantidade de registros aumenta. Os testes foram feitos com blocos de `10.000`, `20.000`, `30.000`, `50.000` e `1.000.000` registros.

Cada registro possui campos de naturezas diferentes, como:

- `ID`: campo numerico usado principalmente para ordenacao e busca.
- `Nome`: campo textual usado para testar ordenacao por string.
- `Valor`: campo numerico usado para comparar outro tipo de ordenacao.

Durante a execucao, o sistema registra:

- Tempo de execucao em milissegundos.
- Numero de comparacoes logicas.
- Numero de trocas ou movimentacoes.
- Numero de verificacoes nas buscas.
- Se o item foi encontrado e em qual posicao.

Os resultados sao exportados para `resultados.csv` e tambem podem ser usados pelo script `graficos.py` para gerar graficos na pasta `graficos`.

## Estrutura do projeto

- `main.cpp`: contem o menu principal, a bateria de testes e a exportacao dos resultados.
- `include/`: contem os arquivos de cabecalho com as definicoes usadas pelo projeto.
- `source/`: contem as implementacoes dos algoritmos, leitura do dataset e metricas.
- `Makefile`: automatiza a compilacao e execucao do projeto.
- `graficos.py`: gera graficos e resumos a partir do arquivo `resultados.csv`.
- `main.tex`: artigo do projeto no modelo academico.
- `resultados.csv`: arquivo gerado com os resultados dos testes.

## Requisitos para rodar

Para executar o projeto, e necessario ter:

- Windows com MinGW/MSYS2 instalado.
- Compilador `g++` disponivel no terminal.
- `mingw32-make` para usar o `Makefile`.
- Python instalado, caso queira gerar os graficos com `graficos.py`.
- Arquivo `MICRODADOS_ENEM_2019.csv` na raiz do projeto.

O projeto foi configurado para compilar com C++17.

## Comandos do Makefile

Compilar o projeto:

```bash
mingw32-make
```

Executar o programa:

```bash
mingw32-make run
```

Executar usando o dataset `MICRODADOS_ENEM_2019.csv`:

```bash
mingw32-make csv
```

Gerar graficos a partir de `resultados.csv`:

```bash
mingw32-make graficos
```

Limpar arquivos gerados:

```bash
mingw32-make clean
```

Recompilar do zero:

```bash
mingw32-make rebuild
```

Tambem e possivel executar diretamente:

```bash
.\ordenacao.exe MICRODADOS_ENEM_2019.csv
```

Ao abrir o programa, o menu permite rodar a bateria completa, ordenar por campos especificos, executar os testes de busca e visualizar uma amostra do dataset.

## Algoritmos de ordenacao

### Bubble Sort

O Bubble Sort compara elementos vizinhos e troca suas posicoes quando estao fora de ordem. E simples de implementar, mas tem desempenho ruim para dados grandes e desordenados, pois sua complexidade media e de pior caso e `O(n^2)`.

No projeto, ele foi util para mostrar como algoritmos quadraticos crescem rapidamente. Para campos desordenados como `Nome` e `Valor`, ele foi pulado em tamanhos maiores para evitar tempo excessivo.

### Merge Sort

O Merge Sort usa a estrategia de dividir para conquistar. Ele divide o vetor em partes menores, ordena cada parte e depois junta tudo de forma ordenada.

Tem complexidade `O(n log n)` e desempenho estavel. No projeto, foi importante como algoritmo eficiente e previsivel, principalmente em comparacao com o Bubble Sort.

### Quick Sort

O Quick Sort escolhe um pivo, separa os dados em grupos menores e maiores que o pivo e ordena recursivamente essas partes.

Na pratica, costuma ser muito rapido. Neste projeto, ele foi o algoritmo mais rapido na maioria dos testes com `Nome` e `Valor`, especialmente nos volumes maiores.

## Algoritmos de busca

### Busca Sequencial

A Busca Sequencial percorre o vetor elemento por elemento ate encontrar o item desejado. Ela nao exige que os dados estejam ordenados.

No melhor caso, encontra o item logo na primeira posicao. No pior caso, precisa percorrer todo o vetor.

### Busca Binaria

A Busca Binaria exige que os dados estejam ordenados. Ela compara o item buscado com o elemento do meio e elimina metade do espaco de busca a cada passo.

Por isso, tem desempenho muito superior em grandes volumes, com complexidade `O(log n)`.

## Resultados principais

### Ordenacao

Nos testes de ordenacao, os principais resultados observados foram:

- Para o campo `ID`, o Bubble Sort teve desempenho muito bom porque os dados ja estavam praticamente ordenados por esse campo. Em `1.000.000` registros, ele realizou `999.999` comparacoes, `0` trocas e levou cerca de `6,1759 ms`.
- Para o campo `Nome`, o Quick Sort foi o mais rapido nos principais tamanhos. Em `1.000.000` registros, levou cerca de `475,2679 ms`.
- Para o campo `Valor`, o Quick Sort tambem se destacou. Em `1.000.000` registros, levou cerca de `547,0114 ms`.
- O Merge Sort manteve comportamento consistente, mas em geral ficou atras do Quick Sort em tempo de execucao.
- O Bubble Sort foi inviavel para campos desordenados em tamanhos grandes por causa da complexidade `O(n^2)`.

Resumo dos melhores tempos registrados:

| Campo | N | Melhor algoritmo | Tempo (ms) |
| --- | ---: | --- | ---: |
| ID | 10.000 | Bubble Sort | 0,0315 |
| ID | 50.000 | Bubble Sort | 0,1739 |
| ID | 1.000.000 | Bubble Sort | 6,1759 |
| Nome | 10.000 | Quick Sort | 3,4079 |
| Nome | 50.000 | Quick Sort | 20,9566 |
| Nome | 1.000.000 | Quick Sort | 475,2679 |
| Valor | 10.000 | Quick Sort | 2,9042 |
| Valor | 50.000 | Quick Sort | 14,4038 |
| Valor | 1.000.000 | Quick Sort | 547,0114 |

### Busca

Nos testes de busca, a diferenca entre Busca Sequencial e Busca Binaria ficou evidente:

- No melhor caso, ambas podem encontrar o item com apenas `1` verificacao.
- No caso medio e no pior caso, a Busca Binaria faz muito menos verificacoes.
- Em `1.000.000` registros, a Busca Sequencial no pior caso fez `1.000.000` verificacoes e levou cerca de `4,6908 ms`.
- No mesmo tamanho, a Busca Binaria no pior caso fez apenas `20` verificacoes e levou cerca de `0,0013 ms`.

Resumo dos resultados de busca:

| N | Caso | Busca Sequencial | Busca Binaria |
| ---: | --- | --- | --- |
| 10.000 | Melhor | 1 verificacao / 0,0004 ms | 1 verificacao / 0,0004 ms |
| 10.000 | Medio | 5.001 verificacoes / 0,0653 ms | 13 verificacoes / 0,0020 ms |
| 10.000 | Pior | 10.000 verificacoes / 0,0587 ms | 14 verificacoes / 0,0011 ms |
| 50.000 | Melhor | 1 verificacao / 0,0004 ms | 1 verificacao / 0,0004 ms |
| 50.000 | Medio | 25.001 verificacoes / 0,1137 ms | 15 verificacoes / 0,0009 ms |
| 50.000 | Pior | 50.000 verificacoes / 1,9372 ms | 16 verificacoes / 0,0016 ms |
| 1.000.000 | Melhor | 1 verificacao / 0,0004 ms | 1 verificacao / 0,0003 ms |
| 1.000.000 | Medio | 500.001 verificacoes / 1,9699 ms | 19 verificacoes / 0,0011 ms |
| 1.000.000 | Pior | 1.000.000 verificacoes / 4,6908 ms | 20 verificacoes / 0,0013 ms |

## Conclusao

O projeto mostra, na pratica, que a escolha do algoritmo influencia diretamente o desempenho de um sistema. Para ordenacao, algoritmos `O(n log n)`, como Merge Sort e Quick Sort, sao muito mais adequados para grandes volumes de dados do que algoritmos `O(n^2)`, como Bubble Sort.

Nos testes realizados, o Quick Sort apresentou os melhores tempos na maioria dos cenarios com dados desordenados. Ja o Bubble Sort so teve bom desempenho no campo `ID` porque os dados estavam praticamente ordenados.

Para busca, a Busca Binaria foi muito superior nos casos medio e pior, principalmente em grandes volumes. A Busca Sequencial e simples e funciona sem ordenar os dados, mas se torna pouco eficiente quando o item esta longe do inicio ou ausente.

Assim, para um sistema real com muitos registros, a melhor estrategia seria ordenar os dados com um algoritmo eficiente, como Quick Sort ou Merge Sort, e depois usar Busca Binaria para consultas rapidas.
