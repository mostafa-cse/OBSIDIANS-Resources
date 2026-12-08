struct PrefixXorBasis
{
    static const int B = 60; // Set to 30 if values fit in 30 bits
    long long d[B];
    int pos[B];

    PrefixXorBasis() {
        clear();
    }

    void clear() {
        memset(d, 0, sizeof(d));
        memset(pos, 0, sizeof(pos));
    }

    void add(long long x, int idx) {
        for (int i = B - 1; i >= 0; i--) {
            if (!((x >> i) & 1LL)) continue;
            if (!d[i]) {
                d[i] = x;
                pos[i] = idx;
                return;
            }
            if (pos[i] < idx) {
                swap(d[i], x);
                swap(pos[i], idx);
            }
            x ^= d[i];
        }
    }

    int size(int l) {
        int cnt = 0;
        for (int i = 0; i < B; i++) {
            if (pos[i] >= l) cnt++;
        }
        return cnt;
    }

    bool possible(int l, long long x) {
        for (int i = B - 1; i >= 0; i--) {
            if (pos[i] >= l) {
                x = min(x, x ^ d[i]);
            }
        }
        return !x;
    }

    long long maxxor(int l, long long x = 0) {
        for (int i = B - 1; i >= 0; i--) {
            if (pos[i] >= l) {
                x = max(x, x ^ d[i]);
            }
        }
        return x;
    }

    long long minxor(int l, long long x = 0) {
        for (int i = B - 1; i >= 0; i--) {
            if (pos[i] >= l) {
                x = min(x, x ^ d[i]);
            }
        }
        return x;
    }

    // 1-based k-th smallest distinct subset XOR in [l, r] (optionally XORed with x)
    long long kth_min(int l, long long k, long long x = 0) {
        int rem = size(l);
        if (k < 1 || (rem < 64 && (unsigned long long)k > (1ULL << rem))) {
            return -1;
        }
        k--;
        long long ans = x;
        for (int i = B - 1; i >= 0; i--) {
            if (pos[i] >= l) {
                rem--;
                if ((k >> rem) & 1LL) {
                    ans = max(ans, ans ^ d[i]);
                } else {
                    ans = min(ans, ans ^ d[i]);
                }
            }
        }
        return ans;
    }

    // 1-based k-th largest distinct subset XOR in [l, r] (optionally XORed with x)
    long long kth_max(int l, long long k, long long x = 0) {
        int rem = size(l);
        if (k < 1 || (rem < 64 && (unsigned long long)k > (1ULL << rem))) {
            return -1;
        }
        k--;
        long long ans = x;
        for (int i = B - 1; i >= 0; i--) {
            if (pos[i] >= l) {
                rem--;
                if ((k >> rem) & 1LL) {
                    ans = min(ans, ans ^ d[i]);
                } else {
                    ans = max(ans, ans ^ d[i]);
                }
            }
        }
        return ans;
    }
};
