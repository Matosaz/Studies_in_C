static void quick(int v[], int esq, int dir){
    if(esq >= dir) return;
    int pivo = v[(esq + dir) /2];
    int i = esq, j = dir;

    do{
        while(v[i] < pivo)i++;
        while(pivo < v[j])j--;
        if(i <= j){
            int aux = v[i];
            v[i] = v[j];
            v[j] = aux;

            i++; j--;
        }
     }while(i <= j);

     quick(v, esq, j);
     quick(v, i, dir);
}