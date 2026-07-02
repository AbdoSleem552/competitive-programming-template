// XOR from 1 to R, skipping numbers where N % 2^x != y
ll XOR_UptoR_SkipModCondition(ll R, ll x, ll y) {
    if (R < y) return 0;
    ll k = ((R - y) >> x);
    return (XOR_UptoR(k) << x) ^ (y * (!(k & 1)));
}
