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
    int dir_l, dir_c, dir_diag; 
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
    caminho_t mais_rico;
    caminho_t mais_seguro;
    caminho_t mais_curto;
    bool encontrou_saida;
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
            inimigo->dir_diag = 0;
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
        if(livre_inimigos(lin, col + inimigo->dir_c, labirinto)){
                col += inimigo->dir_c; //Movimento inicial para a direita
        }
        else if(livre_inimigos(lin, col - inimigo->dir_c, labirinto)){
                    inimigo->dir_c *= -1; //Inverte a direção
                    col = inimigo->posicao.col + inimigo->dir_c; //Movimento para a esquerda
        }
        else{
            inimigo->dir_c *= -1; //Está preso e não gira novamente
        }
            
            break;
        
        case 1:
            if(livre_inimigos(lin + inimigo->dir_l, col, labirinto)){
                lin += inimigo->dir_l;
            }
            else if(livre_inimigos(lin - inimigo->dir_l, col, labirinto)){
                inimigo->dir_l *= -1; //Inverte a direção
                lin = inimigo->posicao.lin + inimigo->dir_l; //Movimento para baixo
            }
            else{
            inimigo->dir_l *= -1; //Está preso e não gira novamente
        }
                break;
        
        case 2: {
            
            
            static const int DIAG_L[4] = {-1, 1, -1, 1};
            static const int DIAG_C[4] = {1, 1, -1, -1};
            //Movimento Diagonal (Cima-Direita, Baixo-Direita, Cima-Esquerda, Baixo-Esquerda)
            
            int dir_inicial = inimigo->dir_diag;
            bool moveu = false;
            
            for(int i = 0; i < 4; i++){
                int dir = (dir_inicial + i) % 4;
                int prox_l = lin + DIAG_L[dir];
                int prox_c = col + DIAG_C[dir];
                
                if(prox_l >= 0 && prox_l < labirinto->lin && prox_c >= 0 && prox_c < labirinto->col){
                    lin = prox_l;
                    col = prox_c;
                    inimigo->dir_diag = dir;
                    moveu = true;
                    break;
                }                
            }
            if(!moveu){
                inimigo->dir_diag = dir_inicial;
            }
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

bool tem_inimigo(int lin, int col, labirinto_t *lab){
    for(int i = 0; i < lab->n_inimigos;i++){
        if(lab->inimigos[i].posicao.lin == lin && lab->inimigos[i].posicao.col == col){
            return true;
        }
    }
    return false;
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



bool casa_valida(int lin, int col, bool tem_chave,labirinto_t *labirinto){
    if(lin < 0 || lin >= labirinto->lin || col < 0 || col >= labirinto->col){
        return false; //Fora da matriz;
    }
    celula_t casa = labirinto->matriz[lin][col]; 

    if(casa.valor == labirinto->tipo.parede || casa.visitada){
        return false; //Casa inválida (Parede ou inimigo);
    }
    if(casa.valor == labirinto->tipo.saida && !tem_chave) return false; //Casa de saída sem chave
    
    for(int i = 0; i < labirinto->n_inimigos; i++){
        if(lin == labirinto->inimigos[i].posicao.lin && col == labirinto->inimigos[i].posicao.col){
            return false; //Casa ocupada por inimigo
        }
    }
    return true;
}

void atualizar_mais_rico(caminho_t atual, labirinto_t *lab){
    caminho_t mais_rico = lab->mais_rico;
    if(atual.n_moedas > mais_rico.n_moedas || 
      (atual.n_moedas == mais_rico.n_moedas && atual.n_passos < mais_rico.n_passos)){
        lab->mais_rico = atual;
    }
}
void atualizar_mais_seguro(caminho_t atual, labirinto_t *lab){
    caminho_t mais_seguro = lab->mais_seguro;
    if(atual.grau_risco < mais_seguro.grau_risco || 
      (atual.grau_risco == mais_seguro.grau_risco && atual.n_moedas > mais_seguro.n_moedas)){
        lab->mais_seguro = atual;
    }
}
void atualizar_mais_curto(caminho_t atual, labirinto_t *lab){
    caminho_t mais_curto = lab->mais_curto;
    if(atual.n_passos < mais_curto.n_passos  || 
      (atual.n_passos == mais_curto.n_passos && atual.grau_risco < mais_curto.grau_risco)){
        lab->mais_curto = atual;
    }
}

void percorrer_labirinto(labirinto_t *lab, int lin, int col, caminho_t atual){
    if(!casa_valida(lin, col,atual.tem_chave, lab)) return;

    
    if(atual.n_passos > 0) atual.grau_risco += grau_risco(lin, col, lab); ; //Soma os riscos a cada passo;


    bool coletou_moeda = false;
    bool coletou_chave = false;

    celula_t *casa = &lab->matriz[lin][col];

    if(casa->valor == lab->tipo.moeda){
        atual.n_moedas++;
        casa->valor = 0; //Remove a moeda após coletá-la;
        coletou_moeda = true;
    }
    else if(casa->valor == lab->tipo.chave){
        atual.tem_chave = true;
        casa->valor = 0;
        coletou_chave = true;
    }

    if(casa->valor == lab->tipo.saida){  
        if(!lab->encontrou_saida){
            lab->mais_rico = atual;
            lab->mais_seguro = atual;
            lab->mais_curto = atual;
            lab->encontrou_saida = true;
        }
        else{
            atualizar_mais_rico(atual, lab);
            atualizar_mais_seguro(atual, lab);
            atualizar_mais_curto(atual, lab);
        }
        if(coletou_moeda) casa->valor = lab->tipo.moeda;
        if(coletou_chave) casa->valor = lab->tipo.chave;
        return;
    }
    casa->visitada = true;

    //Direções:
    // 0 = Cima     1 = Direita     2 = Baixo   3 = Esquerda
    static const int DESL_LIN[4] = {-1, 0, 1, 0};
    static const int DESL_COL[4] = {0, 1, 0, -1};

    inimigo_t *save_inimigos = NULL;
    if(lab->n_inimigos > 0){
        save_inimigos = malloc(lab->n_inimigos * sizeof(inimigo_t));
        salvar_pos_inimigos(lab, save_inimigos);
    }

    for(int dir= 0; dir < 4; dir++){
        int dir_atual = lab->direcoes[dir];
        int prox_lin = lin + DESL_LIN[dir_atual];
        int prox_col = col + DESL_COL[dir_atual];
        
        if(tem_inimigo(prox_lin, prox_col, lab)) continue;//Inimigo na prox casa na instância atual.
        if(lab->n_inimigos > 0) mover_inimigos(lab);
        
        caminho_t prox = atual;
        prox.n_passos++;
        
        percorrer_labirinto(lab, prox_lin, prox_col, prox);
        if(lab->n_inimigos > 0) restaurar_pos_inimigos(lab, save_inimigos);
    }

    free(save_inimigos);
    
    casa->visitada = false;
    if(coletou_moeda) casa->valor = lab->tipo.moeda;
    if(coletou_chave) casa->valor = lab->tipo.chave;
}


void preencher_matriz(FILE *entrada, int lin, int col, labirinto_t *labirinto){
    for(int i = 0; i < lin; i++){
        for(int j = 0; j < col; j++){
            fscanf(entrada, "%d", &labirinto->matriz[i][j].valor); //Preenchendo a matriz com os valores de cada casa
            if(labirinto->matriz[i][j].valor == -2){
                labirinto->matriz[i][j].valor = 0;
            }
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

void exibir(FILE *saida, labirinto_t *labirinto){
    for(int i = 0; i < labirinto->lin; i++){
        for(int j = 0; j < labirinto->col; j++){
            fprintf(saida, "%d ", labirinto->matriz[i][j].valor);
        }
        fprintf(saida, "\n");
    }
    fprintf(saida, "Entrada: (%d, %d)\n", labirinto->entrada.lin, labirinto->entrada.col);
    fprintf(saida, "Saida: (%d, %d)\n", labirinto->saida.lin, labirinto->saida.col);
    fprintf(saida, "Direcoes: %d %d %d %d\n", labirinto->direcoes[0], labirinto->direcoes[1], labirinto->direcoes[2], labirinto->direcoes[3]);
    fprintf(saida, "Tipos: Entrada: %d, Saida: %d, Moeda: %d, Chave: %d\n", labirinto->tipo.entrada, labirinto->tipo.saida, labirinto->tipo.moeda, labirinto->tipo.chave);
    fprintf(saida, "Numero de inimigos: %d\n", labirinto->n_inimigos);
}

void liberar(labirinto_t *labirinto){
    for(int i = 0; i < labirinto->lin; i++){
        free(labirinto->matriz[i]);
    }
    free(labirinto->matriz);
    free(labirinto->inimigos);
    free(labirinto);
}


int main(){

    int x = 1;

    while(true){
        char nome_entrada[32], nome_saida[32];
        sprintf(nome_entrada, "entrada%d.txt", x);
        sprintf(nome_saida, "saida%d.txt", x);

        FILE *entrada = fopen(nome_entrada, "r");
        if(entrada == NULL) break;
        
        FILE *saida = fopen(nome_saida, "w");
        if(saida == NULL){
            printf("Erro ao criar %s\n", nome_saida);
            fclose(entrada);
            break;
        }

        labirinto_t *labirinto = (labirinto_t *)malloc(sizeof(labirinto_t));
        caminho_t inicio;
        labirinto->tipo.parede = -1;
        labirinto->encontrou_saida = false;
        inicio.n_passos = 0;
        inicio.n_moedas = 0;
        inicio.grau_risco = 0;
        inicio.tem_chave = false;

        fscanf(entrada, "%d %d", &labirinto->lin, &labirinto->col); //Linhas e colunas da matriz
        fscanf(entrada, "%d %d", &labirinto->entrada.lin, &labirinto->entrada.col); //Porta de entrada
        fscanf(entrada, "%d %d", &labirinto->saida.lin, &labirinto->saida.col); //Porta de saída
        fscanf(entrada, "%d %d %d %d", &labirinto->direcoes[0], &labirinto->direcoes[1], &labirinto->direcoes[2], &labirinto->direcoes[3]); //Direções a serem seguidas
        fscanf(entrada, "%d %d %d %d", &labirinto->tipo.moeda, &labirinto->tipo.chave, &labirinto->tipo.entrada, &labirinto->tipo.saida); //Valores que serão utilizdas na matriz para representar cada item
        fscanf(entrada, "%d", &labirinto->n_inimigos); //Número de inimigos na matriz
        
        labirinto->matriz = alocar_matriz(labirinto->lin, labirinto->col);
        labirinto->inimigos = malloc(labirinto->n_inimigos * sizeof(inimigo_t)); //Vetor de Struct que armazena o tipo e as posições dos inimigos
        for(int i = 0; i < labirinto->n_inimigos; i++){
            fscanf(entrada, "%d %d %d", &labirinto->inimigos[i].tipo, &labirinto->inimigos[i].posicao.lin, &labirinto->inimigos[i].posicao.col);// Tipo + Posições (x,y) dos inimigos;
            definir_sentido_ini(&labirinto->inimigos[i]);
        }

        preencher_matriz(entrada, labirinto->lin, labirinto->col, labirinto);
        percorrer_labirinto(labirinto, labirinto->entrada.lin, labirinto->entrada.col, inicio);


        if(labirinto->encontrou_saida){
            caminho_t mais_curto = labirinto->mais_curto;
            caminho_t mais_rico = labirinto->mais_rico;
            caminho_t mais_seguro = labirinto->mais_seguro;

            fprintf(saida, "CAMINHO MAIS CURTO:");
            fprintf(saida, "\nM=%d P=%d R=%d\n", mais_curto.n_moedas,mais_curto.n_passos,mais_curto.grau_risco);
            fprintf(saida, "CAMINHO MAIS SEGURO:");
            fprintf(saida, "\nM=%d P=%d R=%d\n", mais_seguro.n_moedas,mais_seguro.n_passos,mais_seguro.grau_risco);
            fprintf(saida, "CAMINHO MAIS RICO:");
            fprintf(saida, "\nM=%d P=%d R=%d", mais_rico.n_moedas,mais_rico.n_passos,mais_rico.grau_risco);
        }
        else{
        fprintf(saida, "0");
        }
        
        liberar(labirinto);
        fclose(entrada);
        fclose(saida);
        x++;
    }
    return 0;
}