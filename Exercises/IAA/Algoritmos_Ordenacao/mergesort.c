void merge(int v[], int ini, int meio, int fim){
    int S1 = meio - ini + 1;
    int S2 = fim - meio;

    int *esq = malloc(S1 * sizeof(int));
    int *dir = malloc(S2 * sizeof(int));

    int i, j, k;

    for(int i = 0; i < S1; i++){
        esq[i] = v[ini + i];
    }
    for(int j = 0; j < S2; j++){
        dir[i] = v[meio + 1 + j];
    }

    i = 0;
    j = 0;
    k = ini;

    while(i < S1 && j < S2){
        if(esq[i] <= dir[j]){
            v[k] = esq[i];
            i++;
        }
        else{
            v[k] = dir[j];
            j++;
        }
        k++
    }

    while(i < S1){
        v[k] = esq[i]
        i++; k++;
    } 

    while(j < S2){
        v[k] = dir[j]
        j++; k++;
    } 

    free(esq);
    free(dir);
}

void mergeSort(int *v, int ini, int fim){
    if(ini >= fim) return;
    int meio = (ini + fim) / 2;

    mergeSort(v, ini, meio);
    mergeSort((v, meio + 1, fim));
    merge(v, ini, meio, fim);
}