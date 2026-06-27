ll fibIndex(string &S) {
    long double log_phi = log10((1 + sqrt(5.0L)) / 2);
    long double log_sqrt5 = log10(sqrt(5.0L));

    int L = S.size();

    int take = min(15, L);
    
    long double prefix = stold(S.substr(0, take));

    long double logS = (L - take) + log10(prefix);

    return llround((logS + log_sqrt5) / log_phi);
}
