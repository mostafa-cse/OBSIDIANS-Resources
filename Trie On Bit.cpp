#include <bits/stdc++.h>
using namespace std;

// B = 30 (32-bit int: 0 থেকে 10^9 পর্যন্ত) -> MAX_NODES = MAX_N * 31 + 5
// B = 62 (64-bit long long: 0 থেকে 10^18 পর্যন্ত) -> MAX_NODES = MAX_N * 63 + 5
static const int MAX_NODES = 6300005;
static const int B = 62;

class BitwiseTrie {
private:
    int trie[MAX_NODES][2];
    int cnt[MAX_NODES];
    int nodes_cnt = 1;

public:
    BitwiseTrie() {
        reset();
    }

    // মাল্টি-টেস্টকেসে O(nodes_cnt) সময়ে দ্রুত রিসেট করার জন্য
    void reset() {
        for (int i = 0; i < nodes_cnt; ++i) {
            trie[i][0] = trie[i][1] = 0;
            cnt[i] = 0;
        }
        nodes_cnt = 1;
    }

    // বর্তমানে ট্রাই-তে মোট কয়টি সংখ্যা আছে
    int size() const {
        return cnt[0];
    }

    // নির্দিষ্ট কোনো সংখ্যা num ট্রাই-তে কয়বার আছে
    int count(long long num) const {
        int cur = 0;
        for (int b = B; b >= 0; --b) {
            int bit = ((unsigned long long)num >> b) & 1;
            cur = trie[cur][bit];
            if (!cur || cnt[cur] == 0) return 0;
        }
        return cnt[cur];
    }

    // delta = +1 হলে insert, delta = -1 হলে remove করবে
    void update(long long num, int delta = 1) {
        if (delta == 0) return;
        if (delta < 0 && count(num) < -delta) return;

        int cur = 0;
        cnt[cur] += delta;
        for (int b = B; b >= 0; --b) {
            int bit = ((unsigned long long)num >> b) & 1;
            if (!trie[cur][bit]) {
                trie[cur][bit] = nodes_cnt++;
            }
            cur = trie[cur][bit];
            cnt[cur] += delta;
        }
    }

    // সর্বোচ্চ (num ^ y) নির্ণয় (ট্রাই খালি থাকলে -1 রিটার্ন করে)
    long long queryMaxXor(long long num) const {
        if (cnt[0] == 0) return -1;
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

    // সর্বনিম্ন (num ^ y) নির্ণয় (ট্রাই খালি থাকলে -1 রিটার্ন করে)
    long long queryMinXor(long long num) const {
        if (cnt[0] == 0) return -1;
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

    // কয়টি y-এর জন্য (num ^ y) কঠোরভাবে k-এর চেয়ে ছোট তা গণনা করে
    int countLessXor(long long num, long long k) const {
        if (cnt[0] == 0 || k <= 0) return 0;
        int cur = 0, ans = 0;
        for (int b = B; b >= 0; --b) {
            int bit_num = ((unsigned long long)num >> b) & 1;
            int bit_k = ((unsigned long long)k >> b) & 1;

            if (bit_k == 1) {
                int same = trie[cur][bit_num];
                if (same) ans += cnt[same];
                cur = trie[cur][bit_num ^ 1];
            } else {
                cur = trie[cur][bit_num];
            }
            if (!cur || cnt[cur] == 0) break;
        }
        return ans;
    }

    // 1-indexed K-তম ক্ষুদ্রতম (num ^ y) নির্ণয় (অবৈধ K হলে -1 রিটার্ন করে)
    long long kthMinXor(long long num, int k) const {
        if (k < 1 || k > cnt[0]) return -1;
        int cur = 0;
        long long res = 0;
        for (int b = B; b >= 0; --b) {
            int bit = ((unsigned long long)num >> b) & 1;
            int same = trie[cur][bit];
            int left_cnt = same ? cnt[same] : 0;

            if (k <= left_cnt) {
                cur = same;
            } else {
                k -= left_cnt;
                res |= (1ULL << b);
                cur = trie[cur][bit ^ 1];
            }
        }
        return res;
    }

    // 1-indexed K-তম বৃহত্তম (num ^ y) নির্ণয়
    long long kthMaxXor(long long num, int k) const {
        if (k < 1 || k > cnt[0]) return -1;
        return kthMinXor(num, cnt[0] - k + 1);
    }
} btr;
