#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX  50000
#define repeticoes 5
long comp, trocas;
int array[MAX];
int original[MAX];
int M = 20;
 
void swap(int i, int j){
    int tmp = array[i];
    array[i] = array[j];
    array[j] = tmp;
    trocas++;
}
void quicksort(int esq, int dir) {
    int i = esq, j = dir;
    int meio = (esq + dir) / 2;
    int pivo = array[meio];
    while (i <= j) {
        while (comp++, array[i] < pivo) i++;
        while (comp++, array[j] > pivo) j--;
        if (i <= j) {
            swap(i, j);
            i++;
            j--;
        }
    }
    if (esq < j){
        quicksort(esq, j);
    }
    if (i < dir){
        quicksort(i, dir);
    }
}
 
void insercao(int esq, int dir){
    for (int i = esq + 1; i<=dir; i++){
        int tmp = array[i];
        int j = i - 1;
        while (j >= esq && (comp++, array[j] > tmp)){
            array[j + 1] = array[j];
            trocas++;
            j--;
        }
        array[j+1] = tmp;
    }
}
void quicksorHibrido(int esq, int dir){
    if(dir - esq + 1 < M){
        insercao(esq,dir);
        return;
    }
    int i = esq;
    int j = dir;
    int meio = (esq + dir) / 2;
    int pivo = array[meio];
    while(i <= j){
        while(comp++, array[i] < pivo){
            i++;
        }
        while(comp++, array[j] > pivo){
            j--;
        }
        if (i<=j){
            swap(i,j);
            i++;
            j--;
        }
    }
    if (esq<j){
        quicksorHibrido(esq,j);
    }
    if (i<dir){
        quicksorHibrido(i,dir);
    }
    
}
int mediana(int a, int b, int c){
    int t;
    comp++; if (a > b) { t = a; a = b; b = t; }
    comp++; if (b > c) { t = b; b = c; c = t; }
    comp++; if (a > b) { b = a; }
    return b;
}
void quicksortHibridoMediana(int esq, int dir){
    if(dir - esq + 1 < M){
        insercao(esq,dir);
        return;
    }
    int i = esq;
    int j = dir;
    int meio = (esq + dir) / 2;
    int pivo = mediana(array[esq], array[meio], array[dir]);;
    while(i <= j){
        while(comp++, array[i] < pivo){
            i++;
        }
        while(comp++, array[j] > pivo){
            j--;
        }
        if (i<=j){
            swap(i,j);
            i++;
            j--;
        }
    }
    if (esq<j){
        quicksortHibridoMediana(esq,j);
    }
    if (i<dir){
        quicksortHibridoMediana(i,dir);
    }
}
void ordena(int versao, int n){
    if(versao == 0){
        quicksort(0,n-1);
    }
    else if(versao == 1){
        quicksorHibrido(0,n-1);
    }
    else{
        quicksortHibridoMediana(0,n-1);
    }
}
char *nomes[] = {"tradicional", "hibrido", "hibrido+mediana"};
char *perfis[] = {"aleatorio", "ordenado", "inverso", "repetidos", "pior caso"};
void gerar(int perfil, int n){
    for(int i = 0; i<n; i++){
        if (perfil==0){
            original[i] = rand() % 100000;
        }
        else if (perfil==1){
            original[i] = i;
        }
        else if (perfil==2){
            original[i] = n-i;
        }
        else if (perfil==3){
            original[i] = rand()%10;
        }
        else {
            original[i] = i;
        }
    }
    if (perfil==4){
        for(int i = n-2; i>=0; i--){
            int meio = (i + n - 1) / 2;
            int temp = original[i];
            original[i] = original[meio];
            original[meio] = temp;
        }
    }
}
int estaOrdenado(int n){
    for(int i = 1; i<n; i++){
        if(array[i-1]>array[i]){
            return 0;
        }
    }
    return 1;
}
double tempo(){
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e9 + ts.tv_nsec;
}
double medir(int versao, int n){
    double total = 0;
    for (int i = 0; i<repeticoes; i++){
        for (int j = 0; j<n; j++){
            array[j] = original[j];
        }
        comp = trocas = 0;
        double t0 = tempo();
        ordena(versao,n);
        double t1 = tempo();
        total += t1-t0;
        if(estaOrdenado(n)==0){
            printf("Array nao ordenado\n");
        }
    }
    return total / repeticoes;
}
void calibracao(){
    int m[] = {5, 10, 20, 30, 50};
    int n = 20000;
    int melhorM = 5;
    double melhorTempo = -1;
    printf("Calibracao de M (hibrido, n=%d, 3 arrays aleatorios)\n",n);
    for (int i = 0; i<5; i++){
        M = m[i];
        double soma = 0;
        for (int j = 0; j < 3; j++){
            srand(100+j);
            gerar(0,n);
            soma += medir(1,n);
        }
        printf(" M = %2d  tempo medio = %.0f ns \n", M, soma/3);
        if(melhorTempo < 0 || soma < melhorTempo){
            melhorTempo = soma;
            melhorM = M;
        }
    }
    M = melhorM;
    printf("M adotado: %d\n\n",M);
}
int main() {
    int tamanhos[] = {1000, 5000, 10000, 50000};
    calibracao();
    srand(1);
    printf("perfil n algoritmo tempo_medio_ns comparacoes trocas\n");
    for(int i = 0; i<5; i++){
        for(int j = 0; j<4; j++){
            int n = tamanhos[j];
            gerar(i,n);
            for(int k = 0; k<3; k++){
                double tempo = medir(k,n);
                printf("%s %d %s %.0f %ld %ld\n", perfis[i], n, nomes[k], tempo, comp, trocas);
            }
        }
    }
    return 0;
}