void insertionSort((int v[], int n)){
    for(int i = 1; i < n; i++){
        int chave = v[i];
        int j = i - 1;
        while(j >= 0){
            if(v[j] > chave){
                v[j + 1] = v[j];
                j--;
            } else break;
        }
        v[j + 1] = chave;
    }
}