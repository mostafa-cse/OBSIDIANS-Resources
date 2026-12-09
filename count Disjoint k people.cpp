// K জনের নিশ্ছেদ দল গণনা: i1 | ... | iK = (1<<M)-1 এবং সবার মধ্যে কমন বিট 0
// ordered = true হলে ক্রমবদ্ধ দল, false হলে ক্রমহীন দল
// শর্ত: কল করার আগে FWHT::MOD-এ একটি মৌলিক সংখ্যা (যেমন 1e9+7) সেট করতে হবে
int count_disjoint_k(const vector<int> &cnt, int M, int K, bool ordered = true) {
    int n = 1 << M, lim = min((int)cnt.size(), n);
    int totalN = 0;
    for (int mask = 0; mask < lim; mask++) totalN += cnt[mask];
    if (K < 0 || K > totalN) return 0;
    if (K == 0) return M == 0;

    vector<int> fact(K + 1, 1), invf(K + 1, 1), permZ(K + 1, 0);
    for (int i = 1; i <= K; i++) fact[i] = mul(fact[i - 1], i);
    invf[K] = power(fact[K], MOD - 2);
    for (int i = K; i >= 1; i--) invf[i - 1] = mul(invf[i], i);

    int Z = lim ? cnt[0] : 0;
    permZ[0] = 1;
    for (int z = 1; z <= K && z <= Z; z++)
        permZ[z] = mul(permZ[z - 1], (Z - z + 1) % MOD);

    if (M == 0) return ordered ? permZ[K] : mul(permZ[K], invf[K]);

    int R = min(K, M);
    vector<vector<int>> f(M + 1, vector<int>(n, 0));
    for (int mask = 1; mask < lim; mask++)
        f[__builtin_popcount(mask)][mask] = cnt[mask] % MOD;
    for (int c = 1; c <= M; c++) transform(f[c], OR, false);

    vector<int> W(R + 1, 0), cur(M + 1), nxt(M + 1);
    for (int mask = 0; mask < n; mask++) {
        for (int c = 1; c <= M; c++) cur[c] = f[c][mask];
        bool neg = (M - __builtin_popcount(mask)) & 1;
        for (int r = 1; r <= R; r++) {
            W[r] = neg ? sub(W[r], cur[M]) : add(W[r], cur[M]);
            if (r == R) break;
            fill(nxt.begin(), nxt.end(), 0);
            for (int a = r; a <= M; a++) if (cur[a])
                for (int b = 1; a + b <= M; b++)
                    nxt[a + b] = add(nxt[a + b], mul(cur[a], f[b][mask]));
            cur.swap(nxt);
        }
    }

    int ans = 0;
    for (int r = 1; r <= R; r++) {
        int nCr = mul(fact[K], mul(invf[r], invf[K - r]));
        ans = add(ans, mul(nCr, mul(permZ[K - r], W[r])));
    }
    return ordered ? ans : mul(ans, invf[K]);
}
