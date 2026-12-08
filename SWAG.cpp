int aggregation(int x, int y) {
    return x | y; // OR
    // return x + y; // SUM (ওভারফ্লো এড়াতে long long ব্যবহার করুন)
    // return max(x, y); // MAX
    // return min(x, y); // MIN
}

struct AggStack {
    stack<pair<int, int>, vector<pair<int, int>>> st;

    void Push(int x, bool is_in = false) {
        int cur = -1;
        if (st.empty()) {
            cur = x;
        } else {
            cur = is_in ? aggregation(st.top().second, x) : aggregation(x, st.top().second);
        }
        st.push({x, cur});
    }

    int Empty() {
        return st.empty();
    }

    void Pop() {
        st.pop();
    }

    int Query() const {
        return st.top().second;
    }
};

struct AggQueue {
    AggStack IN, OUT;

    void Push(int x) {
        IN.Push(x, true);
    }

    void Pop() {
        if (OUT.Empty()) {
            while (!IN.Empty()) {
                int val = IN.st.top().first;
                IN.Pop();
                OUT.Push(val);
            }
        }
        OUT.Pop();
    }

    int Query() {
        if (IN.Empty()) return OUT.Query();
        if (OUT.Empty()) return IN.Query();
        return aggregation(OUT.Query(), IN.Query());
    }
};
