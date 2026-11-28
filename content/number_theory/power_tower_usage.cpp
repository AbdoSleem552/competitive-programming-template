int main() {
    long long M = 100;
    
    // Create the power tower from bottom to top
    // a[0] = Base (2), a[1] = First Exp (3), a[2] = Top Exp (4)
    vector<long long> tower = {2, 3, 4};
    
    long long result = power_tower(tower, M);
    
    cout << "2^(3^4) mod " << M << " = " << result << "\n";
    // Output: 2^(81) mod 100 = 52
    
    return 0;
}
