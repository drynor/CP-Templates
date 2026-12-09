// Li Chao tree: keep lines y = k*x + m added in ANY order, ask "max y at this x". x is an integer in [lo, hi].
// add O(log C), add on a segment O(log^2 C), qry O(log C). Nodes are made only when needed, so hi - lo can be 2e9.
// HOW TO USE
//   LiChao t(lo, hi);
//   t.add(k, m);          line on all x
//   t.add(k, m, l, r);    line only for l <= x <= r
//   t.qry(x);             max at x (LiChao::NEG if no line covers x)
//   want MIN: t.add(-k, -m) and answer = -t.qry(x).   keep |k*x + m| < 4e18
// EXAMPLE
//   LiChao t(0, 10); add(2, -4); add(-1, 5); add(0, 3, 2, 6)  ->  qry(0) = 5, qry(3) = 3, qry(9) = 14
struct LiChao {
    struct Line {
        long long k, m;
        long long f(long long x) const { return k * x + m; }
    };
    static constexpr long long NEG = -(long long)4e18;
    struct Node {
        Line ln;
        int l = -1, r = -1;
    };
    vector<Node> t;
    long long lo, hi;
    LiChao(long long tlo, long long thi, int reserve_nodes = 0) : lo(tlo), hi(thi) {
        t.reserve(reserve_nodes);
        t.push_back({{0, NEG}});
    }
    int nw(Line ln) {
        t.push_back({ln});
        return t.size() - 1;
    }
    void ins(int i, long long s, long long e, Line ln) {
        while (true) {
            long long m = (s + e) >> 1;  // floor, also for negative s
            bool lef = ln.f(s) > t[i].ln.f(s), mid = ln.f(m) > t[i].ln.f(m);
            if (mid) swap(t[i].ln, ln);
            if (s == e) return;
            if (lef != mid) {  // the loser can still win on the left half
                if (t[i].l == -1) { int c = nw(ln); t[i].l = c; return; }
                i = t[i].l; e = m;
            } else {
                if (t[i].r == -1) { int c = nw(ln); t[i].r = c; return; }
                i = t[i].r; s = m + 1;
            }
        }
    }
    void seg(int i, long long s, long long e, long long l, long long r, Line ln) {
        if (r < s || e < l) return;
        if (l <= s && e <= r) { ins(i, s, e, ln); return; }
        long long m = (s + e) >> 1;
        if (l <= m) {
            if (t[i].l == -1) { int c = nw({0, NEG}); t[i].l = c; }
            seg(t[i].l, s, m, l, r, ln);
        }
        if (r > m) {
            if (t[i].r == -1) { int c = nw({0, NEG}); t[i].r = c; }
            seg(t[i].r, m + 1, e, l, r, ln);
        }
    }
    void add(long long k, long long m) { ins(0, lo, hi, {k, m}); }
    void add(long long k, long long m, long long l, long long r) { seg(0, lo, hi, l, r, {k, m}); }
    long long qry(long long x) {
        long long res = NEG, s = lo, e = hi;
        for (int i = 0; i != -1;) {
            res = max(res, t[i].ln.f(x));
            long long m = (s + e) >> 1;
            if (x <= m) i = t[i].l, e = m;
            else i = t[i].r, s = m + 1;
        }
        return res;
    }
};
