// XOR from 1 to R
ll XOR_UptoR(ll R) {
    ll res = 0, i;
    for (i = R - (R % 4); i <= R; i++) 
        res ^= i;
    return res;
}
