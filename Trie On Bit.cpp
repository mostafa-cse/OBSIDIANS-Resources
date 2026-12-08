static const int MAX_NODES = 6400005; // Adjust to ~64 * MAX_INSERTIONS + 5
static const int B = 62;              // Non-negative signed long long-এর জন্য 62 ব্যবহার করা নিরাপদ

class BitwiseTrie {
private:
    int trie[MAX_NODES][2];
    int cnt[MAX_NODES];
    int nodes_cnt = 1;

public:
    BitwiseTrie() {
        reset();
    }

    void reset() {
        for (int i = 0; i < nodes_cnt; ++i) {
            trie[i][0] = trie[i][1] = 0;
            cnt[i] = 0;
        }
        nodes_cnt = 1;
    }

    int count(long long num) {
        int cur = 0;
        for (int b = B; b >= 0; --b) {
            int bit = ((unsigned long long)num >> b) & 1;
            if (!trie[cur][bit]) return 0;
            cur = trie[cur][bit];
        }
        return cnt[cur];
    }

    void insert(long long num) {
        int cur = 0;
        cnt[cur]++;
        for (int b = B; b >= 0; --b) {
            int bit = ((unsigned long long)num >> b) & 1;
            if (!trie[cur][bit]) {
                trie[cur][bit] = nodes_cnt++;
            }
            cur = trie[cur][bit];
            cnt[cur]++;
        }
    }

    void remove(long long num) {
        if (count(num) == 0) return;

        int cur = 0;
        cnt[cur]--;
        for (int b = B; b >= 0; --b) {
            int bit = ((unsigned long long)num >> b) & 1;
            cur = trie[cur][bit];
            cnt[cur]--;
        }
    }

    // সেটে থাকা কয়টি সংখ্যা y-এর জন্য (num ^ y) < k তা গণনা করে
    int countLessXor(long long num, long long k) {
        if (cnt[0] == 0 || k <= 0) return 0;
        int cur = 0;
        int ans = 0;
        for (int b = B; b >= 0; --b) {
            int bit_num = ((unsigned long long)num >> b) & 1;
            int bit_k = ((unsigned long long)k >> b) & 1;

            if (bit_k == 1) {
                // XOR-এর বর্তমান বিট 0 হলে সংখ্যাটি নিশ্চিতভাবে k-এর চেয়ে ছোট হবে
                if (trie[cur][bit_num]) {
                    ans += cnt[trie[cur][bit_num]];
                }
                // এরপর XOR-এর বর্তমান বিট 1 রেখে (k-এর সমান পথে) নিচে নামব
                cur = trie[cur][bit_num ^ 1];
            } else {
                // bit_k == 0 হলে XOR-এর বর্তমান বিট অবশ্যই 0 হতে হবে
                cur = trie[cur][bit_num];
            }

            if (!cur) break;
        }
        return ans;
    }

    long long queryMaxXor(long long num) {
        if (cnt[0] == 0) return 0;
        int cur = 0;
        long long res = 0;
        for (int b = B; b >= 0; --b) {
            int bit = ((unsigned long long)num >> b) & 1;
            int want = bit ^ 1;
            if (trie[cur][want] && cnt[trie[cur][want]] > 0) {
                res |= (1ULL << b);
                cur = trie[cur][want];
            } else {
                cur = trie[cur][bit];
            }
        }
        return res;
    }

    long long queryMinXor(long long num) {
        if (cnt[0] == 0) return 0;
        int cur = 0;
        long long res = 0;
        for (int b = B; b >= 0; --b) {
            int bit = ((unsigned long long)num >> b) & 1;
            if (trie[cur][bit] && cnt[trie[cur][bit]] > 0) {
                cur = trie[cur][bit];
            } else {
                res |= (1ULL << b);
                cur = trie[cur][bit ^ 1];
            }
        }
        return res;
    }
} btr;
