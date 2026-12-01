#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

    //Informações cruciais do ENUNCIADO:
    //*CASA*: célula da matriz.
    //*CASA VÁLIDA*: Está dentro da matriz e não é uma parede e não possui inimigo no passo atual
    //*CASA VAZIA*: 0;

    //*PAREDE INTERNA*: Casa que não pode ser acessada (-1);
    
    //*PASSO*: Movimento para casa válida;
    
    //*CAMINHO*: Começa sempre pela PORTA. É a sequência de passos para solução. Não se pode pisar duas vezes na mesma casa.
    //-> Casas já pisadas se tornam inválidas para um único caminho.
    
    //*CHAVE*: Necessária para abrir a porta de saída. Sem ela o caminho não é considerado solução.
    //Ela é coletada quando estiver na mesma célula e ao coletá-la, ela deixa de existir. Ao efetuar o backatracking
    //de um caminho, a chave é devolvida à casa original.

    //*PORTAS:* Contém uma de ENTRADA e outra de SAÍDA(Só pode ser aberta se houver uma CHAVE no caminho) */

    //*MOEDAS:*São itens coletáveis como as chaves */

    //*INIMIGOS:* São casa inválidas (-2) que trocam de posição a cada passo do caminho
    //-TIPO 00: Só pode andar em linha (Começa pela direita se puder, depois anda para a esquerda até atingir uma casa inválida.) 
    //-TIPO 01: Só pode andar em coluna (Cima e Baixo, até atingir uma casa inválida.) 
    //-TIPO 02: Só pode andar em diagonal (Cima-Direita, Baixo-Direita, Cima-Esquerda, Baixo-Esquerda), ele ignora casas inválidas dentro da matriz */
    //Todos os inimigos podem estar na mesma casa de uma chave, moeda ou porta
    //Ao retornar um passo de backtracking, os inimigos retornam para a casa original.


    //GRAU DE RISCO: Representa quantos inimigos haviam no entorno de cada passo dado. Ele é calculado como a soma do número de inimigos
    //que há nas 8 casas possíveis em volta da casa que está sendo acessada no passo dado.

    //DIREÇÕES: 0: Cima, 1: Direita, 2: Baixo, 3: Esquerda;

typedef struct{
    int entrada;
    int saida;
    int moeda;
    int chave;
    int parede;
} tipo_cel_t;

typedef struct{
    int lin;
    int col;
}posicao_t;

typedef struct{
    int valor;
    int passo;   
    bool visitada;
    int risco;
} celula_t;

typedef struct{
    int tipo;
    posicao_t posicao;
    int dir_l, dir_c; 
    //dir_l: direção da linha, dir_c: direção da coluna
    //1 = direita/cima, -1 = esquerda/baixo
} inimigo_t;

typedef struct{
    int n_passos;
    int n_moedas;
    int grau_risco;
    bool tem_chave;
}caminho_t;

typedef struct{
    int lin, col;
    int n_inimigos;
    celula_t **matriz;  
    tipo_cel_t tipo;
    inimigo_t *inimigos;
    posicao_t entrada, saida;
    caminho_t melhor_caminho;
    int direcoes[4]; //0: Cima, 1: Direita, 2: Baixo, 3: Esquerda
} labirinto_t;


void definir_sentido_ini(inimigo_t *inimigo){
    inimigo->dir_l = 0;
    inimigo->dir_c = 0;
    switch(inimigo->tipo){
        case 0:
            inimigo->dir_c = 1; //Inicia indo para a direita
            break;
        case 1:
            inimigo->dir_l = -1; //Inicia indo para cima
            break;
        case 2:
            inimigo->dir_l = -1; //Inicia indo para cima
            inimigo->dir_c = 1; //Inicia indo para a direita
            break;
        default:
            break;
    }
}

bool livre_inimigos(int lin, int col, labirinto_t *labirinto){
    if(lin < 0 || lin >= labirinto->lin || col < 0 || col >= labirinto->col){
        return false; //Fora da matriz;
    }
    if(labirinto->matriz[lin][col].valor == labirinto->tipo.parede){
        return false; //Parede;
    }
    for(int i = 0; i < labirinto->n_inimigos; i++){
        if(lin == labirinto->inimigos[i].posicao.lin && col == labirinto->inimigos[i].posicao.col){
            return false; //Casa ocupada por inimigo
        }
    }
    return true; 
}


void mover_inimigo(inimigo_t *inimigo, labirinto_t *labirinto){
    int lin = inimigo->posicao.lin;
    int col = inimigo->posicao.col;
    switch(inimigo->tipo){
        case 0:
            col += inimigo->dir_c; //Movimento inicial para a direita
            if(!livre_inimigos(lin, col, labirinto)){
                inimigo->dir_c *= -1; //Inverte a direção
                col = inimigo->posicao.col + inimigo->dir_c; //Movimento para a esquerda
                if(!livre_inimigos(lin, col, labirinto)){
                    col = inimigo->posicao.col;
                }
            }
            
            break;
        
        case 1:
            lin += inimigo->dir_l;
            if(!livre_inimigos(lin, col, labirinto)){
                inimigo->dir_l *= -1; //Inverte a direção
                lin = inimigo->posicao.lin + inimigo->dir_l; //Movimento para baixo
                if(!livre_inimigos(lin, col, labirinto)){
                    lin = inimigo->posicao.lin;
                }
            }
            break;
        
        case 2:
            //Movimento Diagonal (Cima-Direita, Baixo-Direita, Cima-Esquerda, Baixo-Esquerda)
            col += inimigo->dir_c; //Cima-Direita
            lin += inimigo->dir_l;
            if(col < 0 || col >= labirinto->col || lin < 0 || lin >= labirinto->lin){
              inimigo->dir_l *= -1; //Inverte dir_l -> baixo
              lin = inimigo->posicao.lin + inimigo->dir_l;
              col = inimigo->posicao.col + inimigo->dir_c;
            }
            if(col < 0 || col >= labirinto->col || lin < 0 || lin >= labirinto->lin){
              inimigo->dir_l *= -1; //Inverte ambos: dir_l -> cima e dir_c -> esquerda
              inimigo->dir_c *= -1;
              lin = inimigo->posicao.lin + inimigo->dir_l;
              col = inimigo->posicao.col + inimigo->dir_c;
            }
            if(col < 0 || col >= labirinto->col || lin < 0 || lin >= labirinto->lin){
              inimigo->dir_l *= -1; //Inverte dir_l ->baixo.
              lin = inimigo->posicao.lin + inimigo->dir_l;
              col = inimigo->posicao.col + inimigo->dir_c;
            }
            if(col < 0 || col >= labirinto->col || lin < 0 || lin >= labirinto->lin){
                lin = inimigo->posicao.lin;
                col = inimigo->posicao.col;
            }
            break;
        
        default:
            break;
    }
    inimigo->posicao.lin = lin;
    inimigo->posicao.col = col;
}

void mover_inimigos(labirinto_t *labirinto){
    for(int i = 0; i < labirinto->n_inimigos; i++){
        mover_inimigo(&labirinto->inimigos[i], labirinto); //Move todos os inimigos um passo
    }
}

void salvar_pos_inimigos(labirinto_t *labirinto, inimigo_t *destino){
    memcpy(destino, labirinto->inimigos, labirinto->n_inimigos * sizeof(inimigo_t)); //Salva a posição atual dos inimigos
}

void restaurar_pos_inimigos(labirinto_t *labirinto, inimigo_t *origem){
    memcpy(labirinto->inimigos, origem, labirinto->n_inimigos * sizeof(inimigo_t)); //Restaura a última posição salva dos inimigos
}

int grau_risco(int lin, int col, labirinto_t *labirinto){
    int risco = 0;
    for(int i = 0; i < labirinto->n_inimigos; i++){        
        int dist_lin = abs(labirinto->inimigos[i].posicao.lin - lin);
        int dist_col = abs(labirinto->inimigos[i].posicao.col - col);
        if((dist_lin <= 1 && dist_col <= 1) && !(dist_lin == 0 && dist_col == 0)){ //Se o inimigo estiver em uma das 8 adjacentes 
            risco++;
        }
    }    
    return risco;
}

bool casa_valida(int lin, int col, labirinto_t *labirinto){
    if(lin < 0 || lin >= labirinto->lin || col < 0 || col >= labirinto->col){
        return false; //Fora da matriz;
    }
    celula_t casa = labirinto->matriz[lin][col]; 

    if(casa.valor == labirinto->tipo.parede || casa.visitada){
        return false; //Casa inválida (Parede ou inimigo);
    }
    if(casa.valor == labirinto->tipo.saida && !labirinto->tipo.chave) return false; //Casa de saída sem chave
    
    for(int i = 0; i < labirinto->n_inimigos; i++){
        if(lin == labirinto->inimigos[i].posicao.lin && col == labirinto->inimigos[i].posicao.col){
            return false; //Casa ocupada por inimigo
        }
    }
    return true;
}

void preencher_matriz(int lin, int col, labirinto_t *labirinto){
    for(int i = 0; i < lin; i++){
        for(int j = 0; j < col; j++){
            scanf("%d", &labirinto->matriz[i][j].valor); //Preenchendo a matriz com os valores de cada casa
        }
    }
}

celula_t **alocar_matriz(int lin, int col){
    celula_t **m = (celula_t **)calloc(lin, sizeof(celula_t *));
    for(int i = 0; i < lin; i++){
        m[i] = (celula_t *)calloc(col, sizeof(celula_t));
       
    }

    return m;
}

void exibir(labirinto_t *labirinto){
    for(int i = 0; i < labirinto->lin; i++){
        for(int j = 0; j < labirinto->col; j++){
            printf("%d ", labirinto->matriz[i][j].valor);
        }
        printf("\n");
    }
    printf("Entrada: (%d, %d)\n", labirinto->entrada.lin, labirinto->entrada.col);
    printf("Saida: (%d, %d)\n", labirinto->saida.lin, labirinto->saida.col);
    printf("Direcoes: %d %d %d %d\n", labirinto->direcoes[0], labirinto->direcoes[1], labirinto->direcoes[2], labirinto->direcoes[3]);
    printf("Tipos: Entrada: %d, Saida: %d, Moeda: %d, Chave: %d\n", labirinto->tipo.entrada, labirinto->tipo.saida, labirinto->tipo.moeda, labirinto->tipo.chave);
    printf("Numero de inimigos: %d\n", labirinto->n_inimigos);
    printf("Risco: %d", labirinto->matriz[4][2].risco);
}

void exibir_riscos(labirinto_t *labirinto){
    for(int i = 0; i < labirinto->lin; i++){
        for(int j = 0; j < labirinto->col; j++){
            printf("%d ", labirinto->matriz[i][j].risco);
        }
        printf("\n");
    }
}

int main(){
    int lin, col;
    labirinto_t *labirinto = (labirinto_t *) malloc(sizeof(labirinto_t));
    labirinto->tipo.parede = -1;
    scanf("%d %d", &labirinto->lin, &labirinto->col); //Linhas e colunas da matriz
    scanf("%d %d", &labirinto->entrada.lin, &labirinto->entrada.col); //Porta de entrada
    scanf("%d %d", &labirinto->saida.lin, &labirinto->saida.col); //Porta de saída
    scanf("%d %d %d %d", &labirinto->direcoes[0], &labirinto->direcoes[1], &labirinto->direcoes[2], &labirinto->direcoes[3]); //Direções a serem seguidas
    scanf("%d %d %d %d", &labirinto->tipo.entrada, &labirinto->tipo.saida, &labirinto->tipo.moeda, &labirinto->tipo.chave); //Valores que serão utilizdas na matriz para representar cada item
    scanf("%d", &labirinto->n_inimigos); //Número de inimigos na matriz
    
    labirinto->matriz = alocar_matriz(labirinto->lin, labirinto->col);
    labirinto->inimigos = malloc(labirinto->n_inimigos * sizeof(inimigo_t)); //Vetor de Struct que armazena o tipo e as posições dos inimigos
    for(int i = 0; i < labirinto->n_inimigos; i++){
        scanf("%d %d %d", &labirinto->inimigos[i].tipo, &labirinto->inimigos[i].posicao.lin, &labirinto->inimigos[i].posicao.col);// Tipo + Posições (x,y) dos inimigos;
        definir_sentido_ini(&labirinto->inimigos[i]);
    }

    preencher_matriz(labirinto->lin, labirinto->col, labirinto);
    exibir(labirinto);
    return 0;
}