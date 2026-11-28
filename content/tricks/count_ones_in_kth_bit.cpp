// Count the number of times the k-th bit (0-indexed) is set to 1
// in the binary representation of all integers from 0 to n inclusive.
ll count_ones(ll n, ll k) {
    ll x = 1LL << k;
    ll ans = (n + 1) / (x * 2) * x;
    ll rem = (n + 1) % (x * 2);
    ans += max(0ll, rem - x);
    return ans;
}
