// segment tree beats CHMAX: a[i] = max(a[i], v) on [l, r]; ask sum / min of [l, r]. O((n + q) log n). 0-based.
// why it is fast: if min < v < second min, only the min elements change, so we fix the node without going down.
// 2n-1 nodes: root 0, left = i + 1, right = i + 2 * (m - s + 1)
// HOW TO USE
//   beats_chmax st(a);   st.chmax(l, r, v);   st.sum(l, r);   st.mn(l, r);
// EXAMPLE  a = {5, 1, 8, 3}
//   chmax(0, 3, 4)  -> {5, 4, 8, 4}   sum = 21, min = 4
struct beats_chmax {
    static constexpr long long INF = (long long)4e18;
    int n;
    vector<long long> sm, mn1, mn2;  // sum, min, strict second min
    vector<int> cmn;                 // how many elements equal min
    beats_chmax(const vector<long long>& a) : n(a.size()), sm(2 * n), mn1(2 * n), mn2(2 * n), cmn(2 * n) {
        build(0, n - 1, 0, a);
    }
    void pull(int i, int l, int r) {
        sm[i] = sm[l] + sm[r];
        if (mn1[l] == mn1[r]) mn1[i] = mn1[l], cmn[i] = cmn[l] + cmn[r], mn2[i] = min(mn2[l], mn2[r]);
        else if (mn1[l] < mn1[r]) mn1[i] = mn1[l], cmn[i] = cmn[l], mn2[i] = min(mn2[l], mn1[r]);
        else mn1[i] = mn1[r], cmn[i] = cmn[r], mn2[i] = min(mn1[l], mn2[r]);
    }
    void build(int s, int e, int i, const vector<long long>& a) {
        if (s == e) { sm[i] = mn1[i] = a[s]; mn2[i] = INF; cmn[i] = 1; return; }
        int m = (s + e) / 2, l = i + 1, r = i + 2 * (m - s + 1);
        build(s, m, l, a); build(m + 1, e, r, a);
        pull(i, l, r);
    }
    void put(int i, long long v) {  // needs mn2[i] > v
        if (v <= mn1[i]) return;
        sm[i] += (v - mn1[i]) * cmn[i];
        mn1[i] = v;
    }
    void push(int i, int s, int e) {
        int m = (s + e) / 2;
        put(i + 1, mn1[i]); put(i + 2 * (m - s + 1), mn1[i]);
    }
    void chmax(int s, int e, int i, int l, int r, long long v) {
        if (s > r || e < l || mn1[i] >= v) return;
        if (s >= l && e <= r && mn2[i] > v) { put(i, v); return; }
        push(i, s, e);
        int m = (s + e) / 2, lc = i + 1, rc = i + 2 * (m - s + 1);
        chmax(s, m, lc, l, r, v); chmax(m + 1, e, rc, l, r, v);
        pull(i, lc, rc);
    }
    long long qry(int s, int e, int i, int l, int r, bool want_min) {
        if (s > r || e < l) return want_min ? INF : 0;
        if (s >= l && e <= r) return want_min ? mn1[i] : sm[i];
        push(i, s, e);
        int m = (s + e) / 2;
        long long a = qry(s, m, i + 1, l, r, want_min), b = qry(m + 1, e, i + 2 * (m - s + 1), l, r, want_min);
        return want_min ? min(a, b) : a + b;
    }
    void chmax(int l, int r, long long v) { chmax(0, n - 1, 0, l, r, v); }
    long long sum(int l, int r) { return qry(0, n - 1, 0, l, r, false); }
    long long mn(int l, int r) { return qry(0, n - 1, 0, l, r, true); }
};
