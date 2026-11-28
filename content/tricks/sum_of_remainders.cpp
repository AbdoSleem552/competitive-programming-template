long long sumOfRemainders(long long n) {
    long long total_sum = n * n;
    long long subtract_sum = 0;
    
    for (long long l = 1, r; l <= n; l = r + 1) {
        r = n / (n / l);
        long long V = n / l; // The constant floor value for this block
        
        // Sum of arithmetic progression from l to r
        long long num_elements = (r - l + 1);
        long long sum_i = (l + r) * num_elements / 2;
        
        subtract_sum += V * sum_i;
    }
    
    return total_sum - subtract_sum;
}
