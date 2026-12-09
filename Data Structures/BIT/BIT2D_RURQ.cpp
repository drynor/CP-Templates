// 2D BIT, range update + range query: add v to a whole RECTANGLE, ask the sum of a rectangle. 0-based. O(log n * log m).
// inside: 4 BITs on the 2D difference array d (1-based i, j):
//   sum of [1..x][1..y] = (x+1)(y+1)*S(d) - (y+1)*S(d*i) - (x+1)*S(d*j) + S(d*i*j)
// HOW TO USE
//   BIT2D_RURQ b(n, m);   b.upd(x1, y1, x2, y2, v);   b.qry(x1, y1, x2, y2);
// EXAMPLE  3 x 3 grid
//   upd(0, 0, 1, 1, 2); upd(1, 1, 2, 2, 1)  ->  qry(0, 0, 2, 2) = 12, qry(1, 1, 1, 1) = 3
struct BIT2D_RURQ {
    int n, m;
    vector<vector<long long>> t[4];
    BIT2D_RURQ(int tn, int tm) : n(tn + 2), m(tm + 2) {
        for (auto& v : t) v.assign(n, vector<long long>(m, 0));
    }
    void pt(int x, int y, long long v) {  // 1-based point of the difference array
        for (int i = x; i < n; i += i & -i)
            for (int j = y; j < m; j += j & -j) {
                t[0][i][j] += v;
                t[1][i][j] += v * x;
                t[2][i][j] += v * y;
                t[3][i][j] += v * x * y;
            }
    }
    long long pre(int x, int y) {  // 1-based: sum of a over [1..x] x [1..y]
        long long a = 0, b = 0, c = 0, d = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j)
                a += t[0][i][j], b += t[1][i][j], c += t[2][i][j], d += t[3][i][j];
        return a * (x + 1) * (y + 1) - b * (y + 1) - c * (x + 1) + d;
    }
    void upd(int x1, int y1, int x2, int y2, long long v) {
        x1++, y1++, x2++, y2++;
        pt(x1, y1, v); pt(x1, y2 + 1, -v); pt(x2 + 1, y1, -v); pt(x2 + 1, y2 + 1, v);
    }
    long long qry(int x1, int y1, int x2, int y2) {
        x1++, y1++, x2++, y2++;
        return pre(x2, y2) - pre(x1 - 1, y2) - pre(x2, y1 - 1) + pre(x1 - 1, y1 - 1);
    }
};
