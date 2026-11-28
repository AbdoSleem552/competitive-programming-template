ll pisano(ll m){
    ll a=0,b=1;
    for(ll i=0;i<m*m;i++){
        ll c=(a+b)%m;
        a=b;b=c;
        if(a==0&&b==1)
            return i+1;
    }
    return 0;
}
