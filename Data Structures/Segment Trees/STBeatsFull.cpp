// segment tree beats FULL: on a[l..r] do min with v, max with v, or add v; ask sum / max / min of a[l..r].
// O((n + q) log^2 n). 0-based [l, r]. Use the smaller files (Chmin, Chmax, Mod, Sqrt) if you need only one operation.
// 2n-1 nodes: root 0, left = i + 1, right = i + 2 * (m - s + 1)
// HOW TO USE
//   beats st(a);                           a is vector<long long>
//   st.chmin(l, r, v);   a[i] = min(a[i], v)
//   st.chmax(l, r, v);   a[i] = max(a[i], v)
//   st.add(l, r, v);     a[i] += v
//   st.sum(l, r);  st.mx(l, r);  st.mn(l, r);
// EXAMPLE  a = {5, 1, 8, 3}
//   chmin(0, 3, 4)  -> {4, 1, 4, 3}   sum = 12
//   chmax(0, 3, 2)  -> {4, 2, 4, 3}   sum = 13
//   add(1, 2, 10)   -> {4, 12, 14, 3} sum = 33, max = 14, min = 3
struct beats {
    static constexpr long long INF = (long long)4e18;
    int n;
    vector<long long> sm, mx1, mx2, mn1, mn2, lz;  // max, second max, min, second min (strict)
    vector<int> cmx, cmn;                          // how many elements equal max / min
    beats(const vector<long long>& a) : n(a.size()) {
        sm.assign(2 * n, 0); mx1 = mx2 = mn1 = mn2 = lz = sm;
        cmx.assign(2 * n, 0); cmn = cmx;
        build(0, n - 1, 0, a);
    }
    void pull(int i, int l, int r) {
        sm[i] = sm[l] + sm[r];
        if (mx1[l] == mx1[r]) mx1[i] = mx1[l], cmx[i] = cmx[l] + cmx[r], mx2[i] = max(mx2[l], mx2[r]);
        else if (mx1[l] > mx1[r]) mx1[i] = mx1[l], cmx[i] = cmx[l], mx2[i] = max(mx2[l], mx1[r]);
        else mx1[i] = mx1[r], cmx[i] = cmx[r], mx2[i] = max(mx1[l], mx2[r]);
        if (mn1[l] == mn1[r]) mn1[i] = mn1[l], cmn[i] = cmn[l] + cmn[r], mn2[i] = min(mn2[l], mn2[r]);
        else if (mn1[l] < mn1[r]) mn1[i] = mn1[l], cmn[i] = cmn[l], mn2[i] = min(mn2[l], mn1[r]);
        else mn1[i] = mn1[r], cmn[i] = cmn[r], mn2[i] = min(mn1[l], mn2[r]);
    }
    void build(int s, int e, int i, const vector<long long>& a) {
        if (s == e) {
            sm[i] = mx1[i] = mn1[i] = a[s];
            mx2[i] = -INF, mn2[i] = INF, cmx[i] = cmn[i] = 1;
            return;
        }
        int m = (s + e) / 2, l = i + 1, r = i + 2 * (m - s + 1);
        build(s, m, l, a); build(m + 1, e, r, a);
        pull(i, l, r);
    }
    void put_add(int i, int s, int e, long long v) {
        sm[i] += v * (e - s + 1);
        mx1[i] += v; mn1[i] += v;
        if (mx2[i] != -INF) mx2[i] += v;
        if (mn2[i] != INF) mn2[i] += v;
        lz[i] += v;
    }
    void put_chmin(int i, long long v) {  // needs mx2[i] < v
        if (v >= mx1[i]) return;
        sm[i] -= (mx1[i] - v) * cmx[i];
        if (mn1[i] == mx1[i]) mn1[i] = v;       // one distinct value
        else if (mn2[i] == mx1[i]) mn2[i] = v;  // two distinct values
        mx1[i] = v;
    }
    void put_chmax(int i, long long v) {  // needs mn2[i] > v
        if (v <= mn1[i]) return;
        sm[i] += (v - mn1[i]) * cmn[i];
        if (mx1[i] == mn1[i]) mx1[i] = v;
        else if (mx2[i] == mn1[i]) mx2[i] = v;
        mn1[i] = v;
    }
    void push(int i, int s, int e) {
        int m = (s + e) / 2, l = i + 1, r = i + 2 * (m - s + 1);
        if (lz[i]) put_add(l, s, m, lz[i]), put_add(r, m + 1, e, lz[i]), lz[i] = 0;
        put_chmin(l, mx1[i]); put_chmin(r, mx1[i]);
        put_chmax(l, mn1[i]); put_chmax(r, mn1[i]);
    }
    void chmin(int s, int e, int i, int l, int r, long long v) {
        if (s > r || e < l || mx1[i] <= v) return;
        if (s >= l && e <= r && mx2[i] < v) { put_chmin(i, v); return; }
        push(i, s, e);
        int m = (s + e) / 2, lc = i + 1, rc = i + 2 * (m - s + 1);
        chmin(s, m, lc, l, r, v); chmin(m + 1, e, rc, l, r, v);
        pull(i, lc, rc);
    }
    void chmax(int s, int e, int i, int l, int r, long long v) {
        if (s > r || e < l || mn1[i] >= v) return;
        if (s >= l && e <= r && mn2[i] > v) { put_chmax(i, v); return; }
        push(i, s, e);
        int m = (s + e) / 2, lc = i + 1, rc = i + 2 * (m - s + 1);
        chmax(s, m, lc, l, r, v); chmax(m + 1, e, rc, l, r, v);
        pull(i, lc, rc);
    }
    void add(int s, int e, int i, int l, int r, long long v) {
        if (s > r || e < l) return;
        if (s >= l && e <= r) { put_add(i, s, e, v); return; }
        push(i, s, e);
        int m = (s + e) / 2, lc = i + 1, rc = i + 2 * (m - s + 1);
        add(s, m, lc, l, r, v); add(m + 1, e, rc, l, r, v);
        pull(i, lc, rc);
    }
    // what: 0 = sum, 1 = max, 2 = min
    long long qry(int s, int e, int i, int l, int r, int what) {
        if (s > r || e < l) return what == 0 ? 0 : (what == 1 ? -INF : INF);
        if (s >= l && e <= r) return what == 0 ? sm[i] : (what == 1 ? mx1[i] : mn1[i]);
        push(i, s, e);
        int m = (s + e) / 2;
        long long a = qry(s, m, i + 1, l, r, what), b = qry(m + 1, e, i + 2 * (m - s + 1), l, r, what);
        return what == 0 ? a + b : (what == 1 ? max(a, b) : min(a, b));
    }
    void chmin(int l, int r, long long v) { chmin(0, n - 1, 0, l, r, v); }
    void chmax(int l, int r, long long v) { chmax(0, n - 1, 0, l, r, v); }
    void add(int l, int r, long long v) { add(0, n - 1, 0, l, r, v); }
    long long sum(int l, int r) { return qry(0, n - 1, 0, l, r, 0); }
    long long mx(int l, int r) { return qry(0, n - 1, 0, l, r, 1); }
    long long mn(int l, int r) { return qry(0, n - 1, 0, l, r, 2); }
};
