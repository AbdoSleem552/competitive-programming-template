#include <bits/stdc++.h>

using namespace std;

long long total_squares = 0;

vector<int> z_function(const string& s) {
    int n = s.length();
    vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
    }
    return z;
}

void get_crossing_repeats(const string& s, int mid, bool right_heavy) {
    string u = s.substr(0, mid);
    string v = s.substr(mid);

    string ru = u;
    reverse(ru.begin(), ru.end());
    
    vector<int> z1 = z_function(ru);
    vector<int> z2 = z_function(v + "#" + s);

    for (int cnt = 1; cnt <= u.length(); ++cnt) {
        int k1 = (cnt == u.length()) ? 0 : z1[cnt];
        int k2 = z2[v.length() + 1 + u.length() - cnt];
        
        int min_l = max(right_heavy ? 1 : 0, cnt - k2);
        int max_l = min(k1, cnt - 1);
        
        if (min_l <= max_l) {
            total_squares += (max_l - min_l + 1);
        }
    }
}

void main_lorentz(const string& s) {
    int n = s.length();
    if (n <= 1) return;

    int mid = n / 2;
    main_lorentz(s.substr(0, mid));
    main_lorentz(s.substr(mid));

    get_crossing_repeats(s, mid, false);

    string rev_s = s;
    reverse(rev_s.begin(), rev_s.end());
    get_crossing_repeats(rev_s, n - mid, true);
}
