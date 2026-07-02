// XOR from L to R, considering increments of x (x must be a power of two)
ll XOR_FromLtoR_WithIncrement(ll L, ll R, ll x) {
    ll md = L % x;
    x = log2l(x);
    return XOR_UptoR_SkipModCondition(R, x, md) ^ XOR_UptoR_SkipModCondition(L - 1, x, md);
}

