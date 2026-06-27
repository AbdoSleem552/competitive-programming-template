vector<vector<ll>> mul(vector<vector<ll>>&A,
                       vector<vector<ll>>&B,ll mod){
    vector<vector<ll>> C(2,vector<ll>(2));
    for(int i=0;i<2;i++)
        for(int j=0;j<2;j++)
            for(int k=0;k<2;k++)
                C[i][j]=(C[i][j]+A[i][k]*B[k][j])%mod;
    return C;
}
