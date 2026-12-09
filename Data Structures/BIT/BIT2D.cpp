// 2D BIT: add v to ONE cell, ask the sum of a rectangle. 0-based cells, n x m grid. O(log n * log m).
// HOW TO USE
//   BIT2D b(n, m);   b.upd(x, y, v);   b.qry(x1, y1, x2, y2);   (x = row, y = column, corners included)
// EXAMPLE  3 x 3 grid
//   upd(0, 0, 5); upd(1, 2, 3); upd(2, 2, 1)  ->  qry(0, 0, 1, 2) = 8, qry(1, 1, 2, 2) = 4
struct BIT2D {
    int n, m;
    vector<vector<long long>> bit;
    BIT2D(int tn, int tm) : n(tn + 1), m(tm + 1), bit(n, vector<long long>(m, 0)) {}
    void upd(int x, int y, long long v) {
        for (int i = x + 1; i < n; i += i & -i)
            for (int j = y + 1; j < m; j += j & -j) bit[i][j] += v;
    }
    long long qry(int x, int y) {  // sum of [0..x] x [0..y]
        long long r = 0;
        for (int i = x + 1; i > 0; i -= i & -i)
            for (int j = y + 1; j > 0; j -= j & -j) r += bit[i][j];
        return r;
    }
    long long qry(int x1, int y1, int x2, int y2) {
        return qry(x2, y2) - qry(x1 - 1, y2) - qry(x2, y1 - 1) + qry(x1 - 1, y1 - 1);
    }
};
