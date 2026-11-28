int main() {
    // Example usage: The Fibonacci sequence
    // F(n) = 1 * F(n-1) + 1 * F(n-2)
    vector<ll> sequence = {0, 1, 1, 2, 3, 5, 8, 13, 21, 34};
    
    vector<ll> recurrence = berlekampMassey(sequence);
    
    cout << "Linear Recurrence coefficients: ";
    for (ll x : recurrence) {
        cout << x << " ";
    }
    cout << "\n";
    
    // Expected output: 1 1 
    
    return 0;
}