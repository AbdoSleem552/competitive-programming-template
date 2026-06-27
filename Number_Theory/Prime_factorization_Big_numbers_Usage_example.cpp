int main() {
    vector<ull> factors;
    factor(1e17+9ULL, factors);
    sort(factors.begin(), factors.end());
    for (ull f : factors) cout << f << ' ';
}
