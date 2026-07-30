int main() {
    // Get the max sum when choose exact k elements
    int n, k;
    cin >> n >> k;
    vector<ll>A(n);
    for (ll &i:A) cin >> i;

    // 1. Write your unconstrained DP
    auto unconstrained_dp = [&](ll penalty) -> WQS_State {
        WQS_State dp0 = {0, 0};       // Best state NOT picking current
        WQS_State dp1 = {-1e18, 0};   // Best state PICKING current
        
        for (ll x : A) {
            WQS_State next_dp0 = max(dp0, dp1);
            
            // Subtract penalty and increment item count implicitly via struct
            WQS_State next_dp1 = dp0 + WQS_State{x - penalty, 1}; 
            
            dp0 = next_dp0;
            dp1 = next_dp1;
        }
        
        return max(dp0, dp1);
    };

    cout << maximize_exactly_k(k, -1e14, 1e14, unconstrained_dp);

}