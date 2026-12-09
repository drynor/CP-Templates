// Rollback Mo (offline): Mo when ADD is easy but REMOVE is hard (max frequency, DSU, max of something...).
// O(n sqrt n). 0-based [l, r]. It never removes: it adds, then undoes the adds with rollback.
// HOW TO USE
//   MoRollback mo(a);                a is vector<int>, values in [0, n) (compress first)
//   mo.add_query(l, r);  ...         vector<int> ans = mo.solve();
//   your problem: change only the "problem specific" part. add() must save what it changes in hist
//   so rollback() can put it back. Sample = max frequency of a value.
// EXAMPLE  a = {0, 1, 0, 0, 2, 1}
//   queries (0, 5), (1, 2), (3, 5)  ->  ans = {3, 1, 1}
struct MoRollback {
    struct Query { int l, r, idx; };
    vector<int> a;
    vector<Query> qs;
    MoRollback(const vector<int>& ta) : a(ta), cnt(ta.size() + 1, 0) {}
    void add_query(int l, int r) { qs.push_back({l, r, (int)qs.size()}); }

    // ---- problem specific: add() must log what it changes so rollback() can undo it ----
    vector<int> cnt;
    int best = 0;
    vector<pair<int, int>> hist;  // (value, old best)
    void add(int i) { hist.push_back({a[i], best}); best = max(best, ++cnt[a[i]]); }
    int snapshot() { return hist.size(); }
    void rollback(int snap) {
        while ((int)hist.size() > snap) {
            auto [v, old] = hist.back(); hist.pop_back();
            cnt[v]--; best = old;
        }
    }
    int get() { return best; }
    // -------------------------------------------------------------------------------

    vector<int> solve() {
        int n = a.size(), B = max<int>(1, (int)sqrt(n));
        vector<int> ans(qs.size());
        sort(qs.begin(), qs.end(), [&](const Query& x, const Query& y) {
            return x.l / B != y.l / B ? x.l < y.l : x.r < y.r;
        });
        for (int i = 0; i < (int)qs.size();) {
            int blk = qs[i].l / B, border = min(n, (blk + 1) * B);  // first index of the next block
            int R = border - 1;
            int base = snapshot();
            for (; i < (int)qs.size() && qs[i].l / B == blk; i++) {
                auto& q = qs[i];
                if (q.r < border) {  // short query inside one block: brute force
                    int s = snapshot();
                    for (int k = q.l; k <= q.r; k++) add(k);
                    ans[q.idx] = get();
                    rollback(s);
                    continue;
                }
                while (R < q.r) add(++R);
                int s = snapshot();
                for (int k = border - 1; k >= q.l; k--) add(k);
                ans[q.idx] = get();
                rollback(s);
            }
            rollback(base);
        }
        return ans;
    }
};
