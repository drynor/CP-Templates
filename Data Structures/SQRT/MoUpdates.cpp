// Mo with updates (offline): range queries mixed with "a[pos] = val" updates. O(n^(5/3)). 0-based [l, r].
// each query remembers how many updates came before it (its time t); we move l, r AND t.
// HOW TO USE
//   MoUpd mo(a);                     a is vector<int>
//   mo.add_query(l, r);  mo.add_update(pos, val);   in the order they appear in the input
//   vector<int> ans = mo.solve();    ans[k] = answer of the k-th query
//   your problem: change only the "problem specific" part (add, rmv, get). Sample = number of distinct values.
// EXAMPLE  a = {1, 2, 1, 3}
//   add_query(0, 3); add_update(1, 1); add_query(0, 2)  ->  ans = {3, 1}
struct MoUpd {
    struct Query { int l, r, t, idx; };
    struct Update { int pos, val; };  // a[pos] = val
    vector<int> a;
    vector<Query> qs;
    vector<Update> us;
    MoUpd(const vector<int>& ta) : a(ta) {}
    void add_update(int pos, int val) { us.push_back({pos, val}); }
    void add_query(int l, int r) { qs.push_back({l, r, (int)us.size(), (int)qs.size()}); }

    // ---- problem specific ----
    vector<int> cnt = vector<int>(1000001, 0);  // V
    int distinct = 0;
    void add(int x) { if (cnt[x]++ == 0) distinct++; }
    void rmv(int x) { if (--cnt[x] == 0) distinct--; }
    int get() { return distinct; }
    // --------------------------

    vector<int> solve() {
        int n = a.size(), B = max<int>(1, (int)cbrt((double)n * n));
        sort(qs.begin(), qs.end(), [&](const Query& x, const Query& y) {
            if (x.l / B != y.l / B) return x.l < y.l;
            if (x.r / B != y.r / B) return ((x.l / B) & 1) ? x.r > y.r : x.r < y.r;
            return ((x.r / B) & 1) ? x.t > y.t : x.t < y.t;
        });
        vector<int> ans(qs.size());
        int L = 0, R = -1, T = 0;
        auto apply = [&](int k) {  // toggles update k: applying it twice undoes it
            int p = us[k].pos;
            if (L <= p && p <= R) rmv(a[p]), add(us[k].val);
            swap(a[p], us[k].val);
        };
        for (auto& q : qs) {
            while (T < q.t) apply(T++);
            while (T > q.t) apply(--T);
            while (L > q.l) add(a[--L]);
            while (R < q.r) add(a[++R]);
            while (L < q.l) rmv(a[L++]);
            while (R > q.r) rmv(a[R--]);
            ans[q.idx] = get();
        }
        return ans;
    }
};
