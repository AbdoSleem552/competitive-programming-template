vector<int> pf;
vector<int> prime;

void sieve(int A) {
    pf.resize(A);
    for (int i = 2; i < A; i++) {
        if (pf[i] != 0) continue;
        prime.push_back(i);
        for (int j = i; j < A; j += i) if (pf[j] == 0) pf[j] = i;
    }
}

template<class T> void gcd_zeta(vector<T>& a) {
    int n = a.size();
    for (int p : prime) {
        if (p > n) break;
        for (int i = (n - 1) / p; i >= 1; i--) {
            a[i] += a[i * p];
        }
    }
}

template<class T> void gcd_mobius(vector<T>& a) {
    int n = a.size();
    for (int p : prime) {
        if (p > n) break;
        for (int i = 1; i <= (n - 1) / p; i++) {
            a[i] -= a[i * p];
        }
    }
}

template<class T> vector<T> gcd_convolution(vector<T> a, vector<T> b) {
    int n = max(a.size(), b.size());
    a.resize(n); b.resize(n);
    gcd_zeta(a); gcd_zeta(b);
    for (int i=0; i<n; i++) a[i] *= b[i];
    gcd_mobius(a);
    return a;
}



template<class T> void lcm_zeta(vector<T>& a) {
    int n = a.size();
    for (int p : prime) {
        if (p > n) break;
        for (int i = 1; i <= (n - 1) / p; i++) {
            a[i * p] += a[i];
        }
    }
}

template<class T> void lcm_mobius(vector<T>& a) {
    int n = a.size();
    for (int p : prime) {
        if (p > n) break;
        for (int i = (n - 1) / p; i >= 1; i--) {
            a[i * p] -= a[i];
        }
    }
}

template<class T> vector<T> lcm_convolution(vector<T> a, vector<T> b, int sz = -1) {
    int n = max({ int(a.size()), int(b.size()), sz });
    a.resize(n); b.resize(n);
    lcm_zeta(a); lcm_zeta(b);
    for (int i=0; i<n; i++) a[i] *= b[i];
    lcm_mobius(a);
    return a;
}
