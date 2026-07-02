const int B = 20; // Every input vector must need to be of size 1<<B
/*

(*@ \smash{\raisebox{1.2ex}{$z(f(s)) = \sum_{s' \subseteq s} f(s')$}} @*)

(*@ \smash{\raisebox{1.2ex}{$\mathcal{O}(B \cdot 2^B)$}} @*)
*/
// zeta transform is actually SOS DP
vector<int> zeta_transform(vector<int> f) {
    for (int i = 0; i < B; i++) {
        for (int mask = 0; mask < (1 << B); mask++) {
            if ((mask & (1 << i)) != 0) {
                f[mask] += f[mask ^ (1 << i)];// you can change the operator from + to min/gcd to find min/gcd of all f[submasks]
            }
        }
    }
    return f;
}
/*

(*@ \smash{\raisebox{1.2ex}{$\mu(f(s)) = \sum_{s' \subseteq s} (-1)^{|s \setminus s'|} f(s')$}} @*)

(*@ \smash{\raisebox{1.2ex}{$\mathcal{O}(B \cdot 2^B)$}} @*)
*/
vector<int> mobius_transform(vector<int> f) {
    for (int i = 0; i < B; i++) {
        for (int mask = 0; mask < (1 << B); mask++) {
            if ((mask & (1 << i)) != 0) {
                f[mask] -= f[mask ^ (1 << i)];
            }
        }
    }
    return f;
}
vector<int> inverse_zeta_transform(vector<int> f) {
    return mobius_transform(f);
}
vector<int> inverse_mobius_transform(vector<int> f) {
    return zeta_transform(f);
}

/*

(*@ \smash{\raisebox{1.2ex}{$z(f(s)) = \sum_{s \subseteq s'} f(s')$}} @*)

(*@ \smash{\raisebox{1.2ex}{$\mathcal{O}(B \cdot 2^B)$}} @*)
*/

// zeta transform is actually SOS DP
vector<int> zeta_transform_for_supermasks(vector<int> f) {
    for (int i = 0; i < B; i++) {
        for (int mask = (1 << B) - 1 ; mask >= 0 ; mask--) {
            if ((mask & (1 << i)) == 0) f[mask] += f[mask ^ (1 << i)] ;
        }
    }
    return f;
}

/*

(*@ \smash{\raisebox{1.2ex}{$\mu(f(s)) = \sum_{s \subseteq s'} (-1)^{|s' \setminus s|} f(s')$}} @*)

(*@ \smash{\raisebox{1.2ex}{$\mathcal{O}(B \cdot 2^B)$}} @*)
*/
vector<int> mobius_transform_for_supermasks(vector<int> f) {
    for (int i = 0; i < B; i++) {
        for (int mask = 0; mask < (1 << B); mask++) {
            if ((mask & (1 << i)) == 0) f[mask] -= f[mask ^ (1 << i)];
        }
    }
    return f;
}
