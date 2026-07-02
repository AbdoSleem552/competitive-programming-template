bool isSquare(ll x){
    ll r=sqrt(x);
    return r*r==x;
}
bool isFibo(ll x){
    return isSquare(5LL*x*x+4)||
           isSquare(5LL*x*x-4);
}
