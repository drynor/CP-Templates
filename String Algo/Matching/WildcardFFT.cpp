// wildcard matching: find every i where pattern P fits text T at i; '?' (in T or P) matches any char.
// O((n + m) log(n + m)) with 7 NTTs, no 26 factor. Needs NTT.cpp above it.
// idea: each letter gets a random number, '?' = 0. Position j fits iff p * t * (p - t)^2 == 0, and that is never
// negative, so the whole window fits iff the sum is 0. Expand: p^3 t - 2 p^2 t^2 + p t^3 = 3 convolutions (P reversed).
// HOW TO USE
//   vector<int> pos = wildcard_match(T, P);   0-based start positions.   other wildcard: wildcard_match(T, P, '*')
// EXAMPLE
//   wildcard_match("a?bab?b", "a?b")  ->  {0, 3}
vector<int> wildcard_match(const string& T, const string& P, char wild = '?') {
    int n = T.size(), m = P.size();
    if (m == 0 || m > n) return {};
    const int MOD = NTT::MOD;
    static mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    int val[256];
    for (int c = 0; c < 256; c++) val[c] = rng() % (MOD - 1) + 1;
    val[(unsigned char)wild] = 0;

    int sz = 1;
    while (sz < n + m - 1) sz <<= 1;
    vector<int> t1(sz), t2(sz), t3(sz), p1(sz), p2(sz), p3(sz);
    for (int i = 0; i < n; i++) {
        long long v = val[(unsigned char)T[i]];
        t1[i] = v; t2[i] = v * v % MOD; t3[i] = 1LL * t2[i] * v % MOD;
    }
    for (int j = 0; j < m; j++) {  // reversed pattern
        long long v = val[(unsigned char)P[m - 1 - j]];
        p1[j] = v; p2[j] = v * v % MOD; p3[j] = 1LL * p2[j] * v % MOD;
    }
    for (auto* v : {&t1, &t2, &t3, &p1, &p2, &p3}) NTT::ntt(*v, false);
    vector<int> c(sz);
    for (int i = 0; i < sz; i++) {  // p^3 t - 2 p^2 t^2 + p t^3, all in transformed space
        long long x = 1LL * p3[i] * t1[i] % MOD;
        x = (x - 2LL * p2[i] % MOD * t2[i] % MOD + MOD) % MOD;
        x = (x + 1LL * p1[i] * t3[i]) % MOD;
        c[i] = x;
    }
    NTT::ntt(c, true);  // 7 NTTs in total
    vector<int> res;
    for (int i = 0; i + m <= n; i++)
        if (c[i + m - 1] == 0) res.push_back(i);
    return res;
}
