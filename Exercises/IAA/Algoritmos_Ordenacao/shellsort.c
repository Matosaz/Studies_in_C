void shellSort(int v[], int n){
    int h = 1;
    while(h < n/3) h = ((3 * h) + 1);

    while(h >= 1){
        for(int i = h; i < n; i++){
            int chave = v[i];
            int j = i;
            while(j >= h){
                if(v[j-h] > chave){
                    v[j] = v[j - h];
                    j -= h;
                }else break;
            }
            v[j] = chave;
        }
        h = h/3;
    }
}