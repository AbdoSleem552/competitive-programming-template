// Generalized Dinkelbach's Algorithm for Fractional Programming
// Returns the optimal {Sum_V, Sum_W}
pair<long long, long long> maximize_ratio(
    pair<long long, long long> initial_solution, 
    const function<pair<long long, long long>(double)>& oracle) 
{
    long long sv = initial_solution.first;
    long long sw = initial_solution.second;

    while (true) {
        // Current guess for the maximum ratio
        double lambda = (double)sv / sw;

        // Ask the oracle to find the best configuration given this lambda
        // It should maximize sum(v) - lambda * sum(w)
        pair<long long, long long> new_solution = oracle(lambda);

        long long nsv = new_solution.first;
        long long nsw = new_solution.second;

        // Convergence check: if the ratio hasn't changed, we found the maximum
        if (nsv * sw == sv * nsw) {
            break; 
        }

        sv = nsv;
        sw = nsw;
    }

    return {sv, sw};
}
