#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


typedef struct{
    int *peso;
    int *valor;
    int cap;
} mochila_t;

void quicksort_razao(mochila_t *moc, int esq, int dir){
    if(esq >= dir) return;
    int meio = (esq + dir) / 2;
    double pivo = (double)moc->valor[meio] / (double)moc->peso[meio]; 
    int i = esq; 
    int j = dir;

    do{
        while((double)moc->valor[i] / (double)moc->peso[i] > pivo) i++; //invertemos os sinais para ordenar do maior para o menor
        while((double)moc->valor[j] / (double)moc->peso[j]< pivo) j--;
        if(i <= j){
            int aux_peso = moc->peso[i];
            moc->peso[i] = moc->peso[j];
            moc->peso[j] = aux_peso;

            int aux_valor = moc->valor[i];
            moc->valor[i] = moc->valor[j];
            moc->valor[j] = aux_valor;
            i++; j--;   
        }

    }while(i <= j);
    quicksort_razao(moc, esq, j);
    quicksort_razao(moc, i, dir);
}


void quicksort(int v[], int esq, int dir){
    if(esq >= dir) return;
    int pivo = v[(esq + dir) / 2] ;
    int i = esq; 
    int j = dir;
    do{
        while(v[i] < pivo) i++;
        while(v[j] > pivo) j--;
        if(i <= j){
            int aux = v[i];
            v[i] = v[j];
            v[j] = aux;
            i++; j--;   
        }

    }while(i <= j);
    quicksort(v, esq, j);
    quicksort(v, i, dir);
}


int pen_drive(int v[], int n, int c){
    quicksort(v, 0, n-1);
    
    int i = 0;
    while(i < n && v[i] <= c){
        c = c - v[i];
        i++;
    }
    return i;
}

// void mochila_gulosa_sem(int *peso, int *valor, int c, int n){
//     int i = 0;
//     int peso_total = 0;
//     int valor_total = 0;

//     while(i < n && peso_total + peso[i] < c){
//         valor_total += valor[i];
//         peso_total += peso[i];
//         i++;
//     }
// }

int mochila_gulosa(mochila_t *moc, int n){
    int i = 0;
    int peso_total = 0;
    int valor_total = 0;

    while(i < n && peso_total + moc->peso[i] <=  moc->cap){
        valor_total += moc->valor[i];
        peso_total += moc->peso[i];
        i++;
    }
    printf("Peso total da mochila: %d\n", peso_total);
    printf("Valor total da mochila: %d\n", valor_total);
    printf("Arranjo de itens (0,...,%d)\n", i - 1);
    return valor_total;
}


int mochila_backtrack(int i, int cap, mochila_t *moc, int n){
    if(i == n) return 0;

    int nao_leva = mochila_backtrack(i + 1, cap, moc, n);
    int leva = 0;

    if(moc->peso[i] <= cap){
        leva = moc->valor[i] +  mochila_backtrack(i + 1, cap - moc->peso[i], moc, n);
    }
    
    return (nao_leva > leva) ? nao_leva : leva;
}

/*---------FUNÇÕES DE EXIBIÇÃO-----------*/
void exibir(int v[], int n){
    for(int i = 0; i < n; i++){
        printf("%d ", v[i]);
    }
}

void exibir_itens (mochila_t *moc, int n){
    printf("(Peso, valor) = ");
    for(int i = 0; i < n; i++){
        printf("(%d, %d) ", moc->peso[i], moc->valor[i]);
    }
    printf("\n");
}
int main(){
    int v[8] ={2, 6, 8, 1, 9, 5, 10, 21};
    int n = 6;
    exibir(v,n);
    printf("\n");
    quicksort(v, 0, n-1);
    exibir(v,n);
    printf("\n");
    int num = pen_drive(v, 8, 20);
    printf("Num: %d", num);
    printf("\n");
    

    int pesos[]   = {15,  5, 25, 10, 20,  8};
    int valores[] = {45, 30, 50, 40, 70, 40};
    int n_1 = 6;

    // Inicializa a struct com capacidade 40
    mochila_t moc;
    moc.peso = pesos;
    moc.valor = valores;
    moc.cap = 40;

    int valor_otimo = mochila_backtrack(0, moc.cap, &moc, n_1);
    printf("Valor máximo com backtracking: %d\n", valor_otimo);

    exibir_itens(&moc, n);
    quicksort_razao(&moc, 0, n - 1);
    exibir_itens(&moc, n);
    int total = mochila_gulosa(&moc, n);
    printf("Valor máximo com guloso: %d\n", total);


return 0;
}