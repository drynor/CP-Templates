// hash_map: a faster unordered_map (pb_ds gp_hash_table) that anti-hash tests can't break.
// put it BEFORE "#define int long long" (pb_ds headers break under that macro).
// HOW TO USE
//   hash_map<long long, int> m;   m[x]++;   m.erase(x);
//   check a key with m.find(x) != m.end()   (there is no m.count)
//   hash_set<int> s;   s.insert(x);   s.find(x) != s.end()
//   pair keys work too: hash_map<pair<int, int>, int>
// EXAMPLE
//   m[5] += 2; m[7]++;  ->  m[5] = 2, 7 is in m, 9 is not
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;

struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    static uint64_t seed() {
        static const uint64_t s = chrono::steady_clock::now().time_since_epoch().count();
        return s;
    }
    size_t operator()(uint64_t x) const { return splitmix64(x + seed()); }
    template <class A, class B>
    size_t operator()(const pair<A, B>& p) const {  // pair keys
        return splitmix64(splitmix64((uint64_t)p.first + seed()) ^ (uint64_t)p.second);
    }
};

template <class K, class V>
using hash_map = gp_hash_table<K, V, custom_hash>;
template <class K>
using hash_set = gp_hash_table<K, null_type, custom_hash>;  // insert(x), find(x), erase(x)
