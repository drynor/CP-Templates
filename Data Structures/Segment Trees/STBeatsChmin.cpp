// segment tree beats CHMIN: a[i] = min(a[i], v) on [l, r]; ask sum / max of [l, r]. O((n + q) log n). 0-based.
// why it is fast: if second max < v < max, only the max elements change, so we fix the node without going down.
// 2n-1 nodes: root 0, left = i + 1, right = i + 2 * (m - s + 1)
// HOW TO USE
//   beats_chmin st(a);   st.chmin(l, r, v);   st.sum(l, r);   st.mx(l, r);
// EXAMPLE  a = {5, 1, 8, 3}
//   chmin(0, 3, 4)  -> {4, 1, 4, 3}   sum = 12, max = 4
struct beats_chmin {
    static constexpr long long INF = (long long)4e18;
    int n;
    vector<long long> sm, mx1, mx2;  // sum, max, strict second max
    vector<int> cmx;                 // how many elements equal max
    beats_chmin(const vector<long long>& a) : n(a.size()), sm(2 * n), mx1(2 * n), mx2(2 * n), cmx(2 * n) {
        build(0, n - 1, 0, a);
    }
    void pull(int i, int l, int r) {
        sm[i] = sm[l] + sm[r];
        if (mx1[l] == mx1[r]) mx1[i] = mx1[l], cmx[i] = cmx[l] + cmx[r], mx2[i] = max(mx2[l], mx2[r]);
        else if (mx1[l] > mx1[r]) mx1[i] = mx1[l], cmx[i] = cmx[l], mx2[i] = max(mx2[l], mx1[r]);
        else mx1[i] = mx1[r], cmx[i] = cmx[r], mx2[i] = max(mx1[l], mx2[r]);
    }
    void build(int s, int e, int i, const vector<long long>& a) {
        if (s == e) { sm[i] = mx1[i] = a[s]; mx2[i] = -INF; cmx[i] = 1; return; }
        int m = (s + e) / 2, l = i + 1, r = i + 2 * (m - s + 1);
        build(s, m, l, a); build(m + 1, e, r, a);
        pull(i, l, r);
    }
    void put(int i, long long v) {  // needs mx2[i] < v
        if (v >= mx1[i]) return;
        sm[i] -= (mx1[i] - v) * cmx[i];
        mx1[i] = v;
    }
    void push(int i, int s, int e) {
        int m = (s + e) / 2;
        put(i + 1, mx1[i]); put(i + 2 * (m - s + 1), mx1[i]);
    }
    void chmin(int s, int e, int i, int l, int r, long long v) {
        if (s > r || e < l || mx1[i] <= v) return;
        if (s >= l && e <= r && mx2[i] < v) { put(i, v); return; }
        push(i, s, e);
        int m = (s + e) / 2, lc = i + 1, rc = i + 2 * (m - s + 1);
        chmin(s, m, lc, l, r, v); chmin(m + 1, e, rc, l, r, v);
        pull(i, lc, rc);
    }
    long long qry(int s, int e, int i, int l, int r, bool want_max) {
        if (s > r || e < l) return want_max ? -INF : 0;
        if (s >= l && e <= r) return want_max ? mx1[i] : sm[i];
        push(i, s, e);
        int m = (s + e) / 2;
        long long a = qry(s, m, i + 1, l, r, want_max), b = qry(m + 1, e, i + 2 * (m - s + 1), l, r, want_max);
        return want_max ? max(a, b) : a + b;
    }
    void chmin(int l, int r, long long v) { chmin(0, n - 1, 0, l, r, v); }
    long long sum(int l, int r) { return qry(0, n - 1, 0, l, r, false); }
    long long mx(int l, int r) { return qry(0, n - 1, 0, l, r, true); }
};
