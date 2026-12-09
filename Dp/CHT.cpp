// Convex Hull Trick: keep lines y = k*x + m, ask "max y at this x". Slopes must be added in increasing order.
// add O(1) amortized, qry O(log n), qry_mono O(1) amortized (only when x never decreases).
// HOW TO USE
//   CHT c;   c.add(k, m);   c.qry(x);   c.qry_mono(x);   (qry on an empty CHT is not allowed)
//   want MIN: c.add(-k, -m) and answer = -c.qry(x)
//   slopes come in decreasing order: c.add(-k, m) and ask c.qry(-x)
// EXAMPLE
//   add(-1, 5), add(0, 2), add(2, -4)  ->  qry(0) = 5, qry(3) = 2, qry(5) = 6
struct CHT {
    struct Line {
        long long k, m;
        long long f(long long x) const { return k * x + m; }
    };
    vector<Line> h;
    int ptr = 0;
    // b is useless if a and c cross at or before where a and b cross (ka < kb < kc)
    static bool bad(const Line& a, const Line& b, const Line& c) {
        return (__int128)(a.m - c.m) * (b.k - a.k) <= (__int128)(a.m - b.m) * (c.k - a.k);
    }
    void add(long long k, long long m) {
        Line l{k, m};
        if (!h.empty() && h.back().k == k) {
            if (h.back().m >= m) return;
            h.pop_back();
        }
        while (h.size() >= 2 && bad(h[h.size() - 2], h.back(), l)) h.pop_back();
        h.push_back(l);
        ptr = min(ptr, (int)h.size() - 1);
    }
    long long qry(long long x) {  // h must be non-empty
        int lo = 0, hi = h.size() - 1;
        while (lo < hi) {
            int md = (lo + hi) / 2;
            if (h[md].f(x) <= h[md + 1].f(x)) lo = md + 1;
            else hi = md;
        }
        return h[lo].f(x);
    }
    long long qry_mono(long long x) {
        while (ptr + 1 < (int)h.size() && h[ptr + 1].f(x) >= h[ptr].f(x)) ptr++;
        return h[ptr].f(x);
    }
};
