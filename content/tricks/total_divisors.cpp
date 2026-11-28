long long totalDivisors(long long n) {
    long long total_divisors = 0;
    
    for (long long l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        long long V = n / l; 
        
        long long elements_in_block = (r - l + 1);
        total_divisors += V * elements_in_block;
    }
    
    return total_divisors;
}
