struct XorBasis {
    vector<int> basis;
    int N = 0,tmp = 0;
    void add(int x) {
        N++;
        tmp |= x;
        for (auto &i : basis) {
            x = min(x, x ^ i);
        }
        if(!x) return;
        for(auto &i : basis) {
            if ((i ^ x) < i) {
                i ^= x;
            }
        }
        basis.push_back(x);
        sort(basis.begin(), basis.end());
    }
    int size() {
        return (int)basis.size();
    }
    void clear() {
        N = 0;
        tmp = 0;
        basis.clear();
    }
    bool possible(int x) {
        for (auto &i : basis) {
            x = min(x, x ^ i);
        }
        return !x;
    }
    int maxxor(int x=0) {
        for (auto &i : basis) {
            x = max(x, x ^ i);
        }
        return x;
    }
    int minxor(int x = 0) {
        for (auto &i : basis) {
            x = min(x, x ^ i);
        }
        return x;
    }
    int cntxor(int x) { // use modexpo N >= 64
        if (!possible(x)) {
            return 0ll;
        }
        return (1ll << (N - size()));
    }
    int sumOfASubsetSum() { // use modexpo N >= 64
        int ans = tmp * (1ll << (N - 1));
        return ans;
    }
    // 1-based k-th smallest distinct subset XOR
    int kth(int k) {
        int sz = size();
        if (k > (1ll << sz)) {
            return -1;
        }
        k--;
        int ans = 0;
        for (int i = 0; i < sz; i++) {
            if ((k >> i) & 1) {
                ans ^= basis[i];
            }
        }
        return ans;
    }
    long long kth_min(long long k) {
        return kth(k);
    }
    // 1-based k-th largest distinct subset XOR
    long long kth_max(long long k) {
        int sz = size();
        if (k < 1 || (sz < 64 && (unsigned long long)k > (1ULL << sz))) {
            return -1;
        }
        unsigned long long idx = (1ULL << sz) - (unsigned long long)k;
        long long ans = 0;
        for (int i = 0; i < sz; i++) {
            if ((idx >> i) & 1ULL) {
                ans ^= basis[i];
            }
        }
        return ans;
    }
    // 1-based rank of x in sorted distinct subset XORs (-1 if not possible)
    long long rank(long long x) {
        if (!possible(x)) return -1;
        long long ans = 1;
        for (int i = 0; i < size(); i++) {
            int msb = 63 - __builtin_clzll((unsigned long long)basis[i]);
            if ((x >> msb) & 1LL) {
                ans |= (1LL << i);
            }
        }
        return ans;
    }
    // Count of distinct subset XORs strictly less than x (< x)
    long long countLess(long long x) {
        int sz = size();
        if (x <= 0 || sz == 0) return 0;
        unsigned long long lo = 1, hi = (1ULL << sz), ans = 0;
        while (lo <= hi) {
            unsigned long long mid = lo + (hi - lo) / 2;
            if (kth((long long)mid) < x) {
                ans = mid;
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
        }
        return (long long)ans;
    }
    // Merge another XorBasis into this one: O(B^2)
    void merge(const XorBasis &other) {
        long long total_N = N + other.N;
        for (long long x : other.basis) {
            add(x);
        }
        N = total_N;
    }
} xb;


 
