void selectionSort(int v[], int n){
    for(int i = 0; i < n - 1; i++){
        int menor = i;
        for(int j = i + 1; j < n; j++){
            if(v[j] < v[menor]) menor = j;
        }
        int aux = v[i];
        v[i] = v[menor];
        v[menor] = aux;

    }
}