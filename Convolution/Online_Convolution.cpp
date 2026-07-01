// depend on multiply function from (NTT or any convolution engine)
// 1s for n = 2e5
struct OnlineConvolution {
    vector<int> a, b, c;
    int k;
    OnlineConvolution(int n): a(n), b(n), c(n), k(0) {}
    // poly c = poly a * poly b
    // add a[i] = x and b[i] = y and it will return c[i]
    // online!
    int extend(int i, int x, int y) {
        assert(i == k);
        a[k] = x;
        b[k] = y;
        int s = k + 2;
        for (int w = 1; s % w == 0 && w < s; w <<= 1) {
            for (int ri = 0; ri < 2; ri++) {
                if (ri == 0 || w * 2 != s) {
                    vector<int> f(w), g(w);
                    for (int i = 0; i < w; i++) f[i] = a[w - 1 + i], g[i] = b[k - w + 1 + i];
                    f = multiply(f, g);
                    for (int i = 0, j = k; i < f.size() && j < c.size(); i++, j++) {
                        c[j] += f[i];
                        if (c[j] >= mod) c[j] -= mod;
                    }
                }
                swap(a, b);
            }
        }
        return c[k++];
    }
};

void solve() {

    int n = 5; 
    
    // 2. Pad the sequences with zeros up to the required size 'n'
    vector<int> a = {1, 2, 3, 0, 0}; 
    vector<int> b = {4, 5, 6, 0, 0};

    // 3. Initialize the Online Convolution structure
    OnlineConvolution oc(n);

    cout << "Online Convolution Results (A * B):" << "\n";
    cout << "-----------------------------------" << "\n";

    // 4. Feed the elements one by one (Online phase)
    for (int i = 0; i < n; ++i) {
        // At step i, we "reveal" a[i] and b[i] to the algorithm.
        // It immediately computes and returns the i-th coefficient of the result.
        int c_i = oc.extend(i, a[i], b[i]);
        
        cout << "Term x^" << i << " coefficient: " << c_i << "\n";
    }
}