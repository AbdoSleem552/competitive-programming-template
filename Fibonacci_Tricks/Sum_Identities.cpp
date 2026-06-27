ll fibSum(ll n,ll mod){
    return (fib(n+2,mod).first
           -1+mod)%mod;
}
