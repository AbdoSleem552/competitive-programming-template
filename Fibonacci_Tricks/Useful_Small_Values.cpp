// must be F[0] = 0, F[1] = 1
ll lucas(ll n,ll mod){
    auto p=fib(n,mod);
    return (2*p.second - p.first + mod)%mod;
}
