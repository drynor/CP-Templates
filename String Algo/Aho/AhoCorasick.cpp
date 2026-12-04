struct AC {
    int N;
    vector<vector<int>> next, g;
    vector<int> link, out, out_link, dep;
    // vector<string> str;

    AC() { N = 0; node(); }

    int node() {
        next.emplace_back(26, 0);
        link.emplace_back(0);
        out.emplace_back(-1);
        out_link.emplace_back(0);
        dep.emplace_back(0);

        // str.emplace_back("");
        return N++;
    }

    void add(const string& s, int id = 1) {
        int u = 0;
        for (char c : s) {
            int i = c - 'a';
            if (!next[u][i]) {
                int v = node(); dep[v] = dep[u] + 1; next[u][i] = v;
                // str[v] = str[u] + c;
            }
            u = next[u][i];
        }
        out[u] = id;
    }

    void compute() {
        queue<int> q; q.push(0);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int c = 0; c < 26; c++) {
                int v = next[u][c];
                if (!v) {
                    next[u][c] = next[link[u]][c];
                } else {
                    link[v] = (u ? next[link[u]][c] : 0);
                    out_link[v] = (~out[link[v]]) ? link[v] : out_link[link[v]];
                    q.push(v);
                }
            }
        }
        // g.resize(N); for (int i = 1; i < N; i++) g[link[i]].push_back(i);
    }

    int adv(int u, char c) {
        return next[u][c - 'a'];
    }

    void search(const string& T) {
        int cur = 0;
        for (int r = 0; r < (int)T.size(); r++) {
            cur = next[cur][T[r] - 'a'];
            for (int u = ~out[cur] ? cur : out_link[cur]; u; u = out_link[u])
                cout << r - dep[u] + 1 << ' ' << r << '\n';
        }
    }
};
