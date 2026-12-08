#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

bool pode_colocar(int **tab, int col, int lin){
    for(int i = 0; i < col; i++){
        if(tab[lin][i] != 0) return false;
    }
    for(int i = lin, j = col; i >= 0 && j >= 0; i--, j--){
        if(tab[i][j] != 0) return false;
    }
    for(int i = lin, j = col; i < 8 && j >= 0; i++, j--){
        if(tab[i][j] != 0) return false;
    }
    return true;
}

bool coloca_rainha(int **tab, int col){
    if(col >= 8) return true;

    for(int i = 0; i < 8; i++){
        if(pode_colocar(tab, col, i)){
            tab[i][col] = 1;
            
            if(coloca_rainha(tab, col + 1)){
                return true;
            }
            tab[i][col] = 0;
        }
    }
    return false;
}

void imprime_tabuleiro(int **tabuleiro) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf(" %c ", tabuleiro[i][j] ? 'Q' : '.');
        }
        printf("\n");
    }
}

int main() {
    int **tabuleiro = malloc(8 * sizeof(int *));
    for(int i = 0; i < 8; i++){
        tabuleiro[i] = calloc(8, sizeof(int));
    }

    if (coloca_rainha(tabuleiro, 0)) {
        printf("Solucao encontrada:\n\n");
        imprime_tabuleiro(tabuleiro);
    } else {
        printf("Nenhuma solucao encontrada.\n");
    }

    for(int i = 0; i < 8; i++){
        free(tabuleiro[i]);
    }
    free(tabuleiro);

    return 0;
}   