void bubbleSort(int v[], int n){
    for(int i = 0; i < n - 1; i ++){
        int trocou = 0;
        for(int j = 0; j < n - i - 1; j++){
            if(v[j] > v[j+1]){
                int aux = v[i];
                v[i] = v[j];
                v[j] = aux;
            }
        }
    }
    if(!trocou) break;
}

