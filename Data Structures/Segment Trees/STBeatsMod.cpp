// segment tree beats MOD: a[i] %= x on [l, r], set one a[i]; ask sum / max of [l, r]. Values >= 0. 0-based.
// why it is fast: skip a node when its max < x; every real change at least halves a[i]. O((n + q) log n log C).
// 2n-1 nodes: root 0, left = i + 1, right = i + 2 * (m - s + 1)
// HOW TO USE
//   beats_mod st(a);   st.mod(l, r, x);   st.set(i, v);   st.sum(l, r);   st.mx(l, r);
// EXAMPLE  a = {5, 1, 8, 3}
//   mod(0, 3, 3)  -> {2, 1, 2, 0}   sum = 5, max = 2
struct beats_mod {
    int n;
    vector<long long> sm, mxv;
    beats_mod(const vector<long long>& a) : n(a.size()), sm(2 * n), mxv(2 * n) { build(0, n - 1, 0, a); }
    void pull(int i, int l, int r) { sm[i] = sm[l] + sm[r]; mxv[i] = max(mxv[l], mxv[r]); }
    void build(int s, int e, int i, const vector<long long>& a) {
        if (s == e) { sm[i] = mxv[i] = a[s]; return; }
        int m = (s + e) / 2, l = i + 1, r = i + 2 * (m - s + 1);
        build(s, m, l, a); build(m + 1, e, r, a);
        pull(i, l, r);
    }
    void mod(int s, int e, int i, int l, int r, long long x) {
        if (s > r || e < l || mxv[i] < x) return;
        if (s == e) { sm[i] = mxv[i] = mxv[i] % x; return; }
        int m = (s + e) / 2, lc = i + 1, rc = i + 2 * (m - s + 1);
        mod(s, m, lc, l, r, x); mod(m + 1, e, rc, l, r, x);
        pull(i, lc, rc);
    }
    void set(int s, int e, int i, int p, long long v) {
        if (s == e) { sm[i] = mxv[i] = v; return; }
        int m = (s + e) / 2, lc = i + 1, rc = i + 2 * (m - s + 1);
        if (p <= m) set(s, m, lc, p, v); else set(m + 1, e, rc, p, v);
        pull(i, lc, rc);
    }
    long long qry(int s, int e, int i, int l, int r, bool want_max) {
        if (s > r || e < l) return 0;  // values are >= 0
        if (s >= l && e <= r) return want_max ? mxv[i] : sm[i];
        int m = (s + e) / 2;
        long long a = qry(s, m, i + 1, l, r, want_max), b = qry(m + 1, e, i + 2 * (m - s + 1), l, r, want_max);
        return want_max ? max(a, b) : a + b;
    }
    void mod(int l, int r, long long x) { mod(0, n - 1, 0, l, r, x); }
    void set(int p, long long v) { set(0, n - 1, 0, p, v); }
    long long sum(int l, int r) { return qry(0, n - 1, 0, l, r, false); }
    long long mx(int l, int r) { return qry(0, n - 1, 0, l, r, true); }
};
