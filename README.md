# Estudo Comparativo de Três Versões do Quicksort

Trabalho prático de Projeto e Análise de Algoritmos — Engenharia da Computação, PUC Minas.

**Autores:** Alexandre Versiani Raposo e Guilherme Meireles Farias.

## Objetivo

Comparar o Quicksort tradicional, a versão híbrida com Insertion Sort e a versão híbrida com mediana de três, relacionando o desempenho experimental à análise de complexidade.

| Versão | Implementação | Pivô | Intervalos pequenos |
| --- | --- | --- | --- |
| A | `quicksort()` | Elemento central | Quicksort |
| B | `quicksorHibrido()` | Elemento central | Insertion Sort quando s < M |
| C | `quicksortHibridoMediana()` | Mediana do primeiro, central e último valores | Insertion Sort quando s < M |

## Arquivos

- [`quicksort.c`](quicksort.c): código-fonte final, incluindo geração, calibração, ordenação, medição e validação.
- [`calibracao.csv`](calibracao.csv): cinco resultados médios da calibração de M, em nanossegundos.
- [`resultados.csv`](resultados.csv): 60 registros comparativos utilizados no artigo.
- [`artigo.pdf`](artigo.pdf): artigo científico final.

## Compilação e execução

Requisitos: ambiente Linux ou WSL 2 com GCC e suporte POSIX a `clock_gettime()` e `CLOCK_MONOTONIC`. Não há dependências externas de terceiros.

Na raiz da pasta baixada, em um terminal Linux:

```bash
gcc quicksort.c -o quicksort
./quicksort
```

Esse é o comando de compilação utilizado no ambiente experimental descrito no artigo, sem flags explícitas de otimização.

Em um ambiente Ubuntu/WSL 2, caso seja necessário instalar o compilador:

```bash
sudo apt update
sudo apt install -y build-essential
```

Uma alternativa de compilação explícita em C11/POSIX para a demonstração é:

```bash
gcc -std=c11 -D_POSIX_C_SOURCE=200809L -O2 -Wall -Wextra -Wpedantic quicksort.c -o quicksort
./quicksort
```

A alternativa com `-O2` não reproduz as condições de compilação do artigo. Não é necessário modificar o código nem fornecer parâmetros de entrada. O programa gera os vetores automaticamente. Para guardar a saída de uma nova execução sem substituir os dados publicados:

```bash
./quicksort > nova_execucao.txt
```

## Procedimento experimental

- Calibração da versão B: M = 5, 10, 20, 30 e 50; três vetores aleatórios de 20.000 elementos (seeds 100, 101 e 102); cinco repetições por vetor. Total: 75 ordenações.
- Comparação: seed inicial 1, cinco perfis (aleatório, ordenado, inverso, repetidos e pior caso construído para A), quatro tamanhos (1.000, 5.000, 10.000 e 50.000), três versões e cinco repetições. Total: 300 ordenações e 60 registros.
- `gerar()` implementa todos os perfis, incluindo a entrada adversarial que provoca sucessivas escolhas do menor elemento como pivô central. Não são necessários arquivos de entrada externos.
- Cada repetição recebe uma cópia da mesma massa original. O tempo apresentado é a média das cinco repetições; as comparações e trocas são da última, pois a ordenação é determinística sob as mesmas condições. A validação verifica a ordem crescente, não a preservação de todos os valores originais.
- O tempo inclui seleção da versão, ordenação e atualização dos contadores, excluindo geração, cópia, validação e impressão. A métrica de trocas inclui deslocamentos do Insertion Sort e não equivale ao total de escritas no vetor.

## Ambiente dos resultados publicados

AMD Ryzen 5 5600X (6 núcleos, 12 threads), 16 GB DDR4, CachyOS (Linux), GCC 16.2.1 (20261122). Editor: Visual Studio Code. Compilação: `gcc quicksort.c -o quicksort`.

Os tempos e o M selecionado podem variar em outra execução. A reprodução exata das sequências pseudoaleatórias requer a mesma implementação da biblioteca C; os CSVs preservam os resultados analisados no artigo.

## Dados e resultados

Os CSVs usam UTF-8, vírgula como separador e tempos em nanossegundos (ns). Para converter em milissegundos, dividir por 1.000.000.

`calibracao.csv`: `M`, `tempo_medio_ns`.

`resultados.csv`: `perfil`, `n`, `algoritmo`, `tempo_medio_ns`, `comparacoes`, `trocas`, `M_adotado`. A correspondência entre `algoritmo` e versões é: `tradicional` = A, `hibrido` = B, `hibrido+mediana` = C. O campo `M_adotado` registra o valor comum da calibração; A não utiliza esse limite.

Na execução analisada, M = 50 apresentou o menor tempo médio (1,132401 ms). B e C foram mais rápidas que A nas 20 combinações de perfil e tamanho. No pior caso gerado, com 50.000 elementos, A, B e C levaram aproximadamente 833,30 ms, 825,18 ms e 0,9844 ms, respectivamente. C reduziu as comparações em 99,93% em relação a A.

Nos perfis usuais, o crescimento observado foi compatível com Θ(n log n). A e B apresentaram crescimento quadrático no pior caso construído; C evitou a sequência de partições extremas nessa entrada. As três versões mantêm pior caso teórico Θ(n²). Os resultados são limitados às entradas e ao ambiente avaliados e não estabelecem superioridade estatística para diferenças pequenas.

## Referências

- Hoare, C. A. R. (1962). *Quicksort*. The Computer Journal, 5(1), 10–16. DOI: 10.1093/comjnl/5.1.10.
- Bentley, J. L.; McIlroy, M. D. (1993). *Engineering a sort function*. Software: Practice and Experience, 23(11), 1249–1265. DOI: 10.1002/spe.4380231105.
