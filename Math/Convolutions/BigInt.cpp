// Signed big integer, base 10 little-endian digits. Needs NTT struct (Math/Convolutions/NTT.cpp).
// + - O(n), * O(n log n) via NTT (exact up to ~1e7 digits), / % O(n * m * 10) long division (truncates like C++).
// Usage: BigInt a("-123456789"), b = 42; cin >> a; cout << a * b + 7 << '\n'; a /= b; if (a < b) ...
struct BigInt {
    vector<int> d; bool neg = false;
    BigInt(long long x = 0) {
        neg = x < 0; if (neg) x = -x;
        do d.push_back(x % 10), x /= 10; while (x);
    }
    BigInt(const string &s) {
        neg = s[0] == '-';
        for (int i = (int)s.size() - 1; i >= (int)neg; i--) d.push_back(s[i] - '0');
        if (d.empty()) d.push_back(0);
        trim();
    }
    void trim() {
        while (d.size() > 1 && !d.back()) d.pop_back();
        if (d.size() == 1 && !d[0]) neg = false;
    }
    static int cmpAbs(const BigInt &a, const BigInt &b) {
        if (a.d.size() != b.d.size()) return a.d.size() < b.d.size() ? -1 : 1;
        for (int i = (int)a.d.size() - 1; i >= 0; i--)
            if (a.d[i] != b.d[i]) return a.d[i] < b.d[i] ? -1 : 1;
        return 0;
    }
    static BigInt addAbs(const BigInt &a, const BigInt &b) {
        BigInt r; r.d.clear();
        for (int i = 0, c = 0; i < (int)max(a.d.size(), b.d.size()) || c; i++) {
            c += (i < (int)a.d.size() ? a.d[i] : 0) + (i < (int)b.d.size() ? b.d[i] : 0);
            r.d.push_back(c % 10), c /= 10;
        }
        return r;
    }
    static BigInt subAbs(const BigInt &a, const BigInt &b) { // needs |a| >= |b|
        BigInt r = a; r.neg = false;
        for (int i = 0, br = 0; i < (int)r.d.size(); i++) {
            r.d[i] -= br + (i < (int)b.d.size() ? b.d[i] : 0);
            br = r.d[i] < 0; if (br) r.d[i] += 10;
        }
        r.trim(); return r;
    }
    BigInt operator-() const { BigInt r = *this; r.neg = !neg; r.trim(); return r; }
    friend BigInt operator+(const BigInt &a, const BigInt &b) {
        BigInt r;
        if (a.neg == b.neg) r = addAbs(a, b), r.neg = a.neg;
        else if (cmpAbs(a, b) >= 0) r = subAbs(a, b), r.neg = a.neg;
        else r = subAbs(b, a), r.neg = b.neg;
        r.trim(); return r;
    }
    friend BigInt operator-(const BigInt &a, const BigInt &b) { return a + (-b); }
    friend BigInt operator*(const BigInt &a, const BigInt &b) {
        BigInt r; r.d = ntt.conv(a.d, b.d);
        long long c = 0;
        for (int i = 0; i < (int)r.d.size() || c; i++) {
            if (i == (int)r.d.size()) r.d.push_back(0);
            c += r.d[i]; r.d[i] = c % 10; c /= 10;
        }
        r.neg = a.neg ^ b.neg; r.trim(); return r;
    }
    static pair<BigInt, BigInt> divmod(const BigInt &a, const BigInt &b) {
        BigInt q, r, B = b; B.neg = false;
        q.d.assign(a.d.size(), 0);
        for (int i = (int)a.d.size() - 1; i >= 0; i--) {
            r.d.insert(r.d.begin(), a.d[i]); r.trim();
            while (cmpAbs(r, B) >= 0) r = subAbs(r, B), q.d[i]++;
        }
        q.neg = a.neg ^ b.neg; r.neg = a.neg;
        q.trim(); r.trim(); return {q, r};
    }
    friend BigInt operator/(const BigInt &a, const BigInt &b) { return divmod(a, b).first; }
    friend BigInt operator%(const BigInt &a, const BigInt &b) { return divmod(a, b).second; }
    BigInt &operator+=(const BigInt &o) { return *this = *this + o; }
    BigInt &operator-=(const BigInt &o) { return *this = *this - o; }
    BigInt &operator*=(const BigInt &o) { return *this = *this * o; }
    BigInt &operator/=(const BigInt &o) { return *this = *this / o; }
    BigInt &operator%=(const BigInt &o) { return *this = *this % o; }
    friend bool operator<(const BigInt &a, const BigInt &b) {
        if (a.neg != b.neg) return a.neg;
        return a.neg ? cmpAbs(a, b) > 0 : cmpAbs(a, b) < 0;
    }
    friend bool operator==(const BigInt &a, const BigInt &b) { return a.neg == b.neg && a.d == b.d; }
    friend bool operator!=(const BigInt &a, const BigInt &b) { return !(a == b); }
    friend bool operator>(const BigInt &a, const BigInt &b) { return b < a; }
    friend bool operator<=(const BigInt &a, const BigInt &b) { return !(b < a); }
    friend bool operator>=(const BigInt &a, const BigInt &b) { return !(a < b); }
    friend ostream &operator<<(ostream &o, const BigInt &a) {
        if (a.neg) o << '-';
        for (int i = (int)a.d.size() - 1; i >= 0; i--) o << a.d[i];
        return o;
    }
    friend istream &operator>>(istream &in, BigInt &a) { string s; in >> s; a = BigInt(s); return in; }
};
