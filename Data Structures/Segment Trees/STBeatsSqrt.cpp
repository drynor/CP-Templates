// segment tree beats SQRT: a[i] = floor(sqrt(a[i])) on [l, r], set one a[i]; ask sum / max. Values >= 0. 0-based.
// why it is fast: skip a node when its max <= 1; any value <= 1e18 reaches 1 after about 6 square roots.
// 2n-1 nodes: root 0, left = i + 1, right = i + 2 * (m - s + 1)
// HOW TO USE
//   beats_sqrt st(a);   st.root(l, r);   st.set(i, v);   st.sum(l, r);   st.mx(l, r);
// EXAMPLE  a = {16, 2, 99, 1}
//   root(0, 3)  -> {4, 1, 9, 1}   sum = 15, max = 9
struct beats_sqrt {
    int n;
    vector<long long> sm, mxv;
    beats_sqrt(const vector<long long>& a) : n(a.size()), sm(2 * n), mxv(2 * n) { build(0, n - 1, 0, a); }
    static long long isqrt(long long x) {
        long long r = sqrtl((long double)x);
        while (r * r > x) r--;
        while ((r + 1) * (r + 1) <= x) r++;
        return r;
    }
    void pull(int i, int l, int r) { sm[i] = sm[l] + sm[r]; mxv[i] = max(mxv[l], mxv[r]); }
    void build(int s, int e, int i, const vector<long long>& a) {
        if (s == e) { sm[i] = mxv[i] = a[s]; return; }
        int m = (s + e) / 2, l = i + 1, r = i + 2 * (m - s + 1);
        build(s, m, l, a); build(m + 1, e, r, a);
        pull(i, l, r);
    }
    void root(int s, int e, int i, int l, int r) {
        if (s > r || e < l || mxv[i] <= 1) return;
        if (s == e) { sm[i] = mxv[i] = isqrt(mxv[i]); return; }
        int m = (s + e) / 2, lc = i + 1, rc = i + 2 * (m - s + 1);
        root(s, m, lc, l, r); root(m + 1, e, rc, l, r);
        pull(i, lc, rc);
    }
    void set(int s, int e, int i, int p, long long v) {
        if (s == e) { sm[i] = mxv[i] = v; return; }
        int m = (s + e) / 2, lc = i + 1, rc = i + 2 * (m - s + 1);
        if (p <= m) set(s, m, lc, p, v); else set(m + 1, e, rc, p, v);
        pull(i, lc, rc);
    }
    long long qry(int s, int e, int i, int l, int r, bool want_max) {
        if (s > r || e < l) return 0;
        if (s >= l && e <= r) return want_max ? mxv[i] : sm[i];
        int m = (s + e) / 2;
        long long a = qry(s, m, i + 1, l, r, want_max), b = qry(m + 1, e, i + 2 * (m - s + 1), l, r, want_max);
        return want_max ? max(a, b) : a + b;
    }
    void root(int l, int r) { root(0, n - 1, 0, l, r); }
    void set(int p, long long v) { set(0, n - 1, 0, p, v); }
    long long sum(int l, int r) { return qry(0, n - 1, 0, l, r, false); }
    long long mx(int l, int r) { return qry(0, n - 1, 0, l, r, true); }
};
