// Fast Walsh-Hadamard Transform (XOR, OR, AND Convolution)
// Time: O(V log V), where V is the smallest power of 2 >= max array size.
// Set MOD = 0 for exact 64-bit arithmetic, or an odd prime (e.g., 998244353, 1e9+7).
namespace FWHT {
    const int XOR = 0, OR = 1, AND = 2;
    int MOD = 0;

    int add(int a, int b) {
        if (!MOD) return a + b;
        a += b;
        return a >= MOD ? a - MOD : a;
    }

    int sub(int a, int b) {
        if (!MOD) return a - b;
        a -= b;
        return a < 0 ? a + MOD : a;
    }

    int mul(int a, int b) {
        if (!MOD) return a * b;
        return (a * b) % MOD;
    }

    int power(int a, int b) {
        int res = 1;
        if (MOD) a = (a % MOD + MOD) % MOD;
        while (b > 0) {
            if (b & 1) res = mul(res, a);
            a = mul(a, a);
            b >>= 1;
        }
        return res;
    }

    // In-place forward (inv = false) or inverse (inv = true) transform.
    // Requirement: a.size() must be a power of 2.
    void transform(vector<int> &a, int op, bool inv) {
        int n = (int)a.size();
        if (MOD) {
            for (int &x : a) {
                if (x < 0 || x >= MOD) x = (x % MOD + MOD) % MOD;
            }
        }
        for (int len = 1; len < n; len <<= 1) {
            for (int i = 0; i < n; i += (len << 1)) {
                for (int j = 0; j < len; j++) {
                    int u = a[i + j];
                    int v = a[i + j + len];
                    if (op == XOR) {
                        a[i + j] = add(u, v);
                        a[i + j + len] = sub(u, v);
                    } else if (op == OR) {
                        if (!inv) a[i + j + len] = add(u, v);
                        else      a[i + j + len] = sub(v, u);
                    } else {
                        if (!inv) a[i + j] = add(u, v);
                        else      a[i + j] = sub(u, v);
                    }
                }
            }
        }
        if (inv && op == XOR) {
            if (!MOD) {
                for (int &x : a) x /= n;
            } else {
                int inv_n = power(n, MOD - 2);
                for (int &x : a) x = mul(x, inv_n);
            }
        }
    }

    // Returns C where C[i op j] = sum(A[i] * B[j]).
    vector<int> convolve(vector<int> a, vector<int> b, int op) {
        int sz = 1;
        int mx = max((int)a.size(), (int)b.size());
        while (sz < mx) sz <<= 1;
        a.resize(sz, 0);
        b.resize(sz, 0);

        transform(a, op, false);
        transform(b, op, false);
        for (int i = 0; i < sz; i++) {
            a[i] = mul(a[i], b[i]);
        }
        transform(a, op, true);
        return a;
    }

    // Returns A convolved with itself k times (A^k) under op.
    vector<int> convolve_pow(vector<int> a, int k, int op) {
        int sz = 1;
        int mx = (int)a.size();
        while (sz < mx) sz <<= 1;
        a.resize(sz, 0);

        transform(a, op, false);
        for (int i = 0; i < sz; i++) {
            a[i] = power(a[i], k);
        }
        transform(a, op, true);
        return a;
    }
}
