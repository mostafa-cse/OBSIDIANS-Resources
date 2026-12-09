// Subset Convolution: C[k] = sum_{i | j = k, i & j = 0} A[i] * B[j]
vector<long long> subset_convolution(const vector<long long>& A, const vector<long long>& B) {
    int n = 1, m = 0;
    while (n < (int)max(A.size(), B.size())) { n <<= 1; m++; }

    vector<vector<long long>> f(m + 1, vector<long long>(n, 0));
    vector<vector<long long>> g(m + 1, vector<long long>(n, 0));
    vector<vector<long long>> h(m + 1, vector<long long>(n, 0));

    for (int mask = 0; mask < (int)A.size(); mask++)
        f[__builtin_popcount(mask)][mask] = A[mask] % MOD;
    for (int mask = 0; mask < (int)B.size(); mask++)
        g[__builtin_popcount(mask)][mask] = B[mask] % MOD;

    for (int p = 0; p <= m; p++) {
        fwht(f[p], false, 1);
        fwht(g[p], false, 1);
    }
    for (int i = 0; i <= m; i++)
        for (int j = 0; i + j <= m; j++)
            for (int mask = 0; mask < n; mask++)
                h[i + j][mask] = (h[i + j][mask] + f[i][mask] * g[j][mask]) % MOD;

    for (int p = 0; p <= m; p++) fwht(h[p], true, 1);

    vector<long long> C(n);
    for (int mask = 0; mask < n; mask++)
        C[mask] = h[__builtin_popcount(mask)][mask];
    return C;
}
