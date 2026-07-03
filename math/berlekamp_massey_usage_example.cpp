int main() {
    // Example: Fibonacci Sequence {0, 1, 1, 2, 3, 5, 8, 13}
    vector<ll> S = {0, 1, 1, 2, 3, 5, 8, 13};
    
    // Find the recurrence: will output 2 elements (1, 1) because F[n] = 1*F[n-1] + 1*F[n-2]
    vector<ll> rec = LinearRecurrence::berlekamp_massey(S);
    
    // Find the 1000th Fibonacci number modulo 1e9+7
    ll f_1000 = LinearRecurrence::solve(S, 1000);
    
    return 0;
}
