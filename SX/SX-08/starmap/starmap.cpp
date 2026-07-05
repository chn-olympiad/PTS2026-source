#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

template <class T> ostream& operator<< (ostream& out, const vector<T>& v) {
    out << '[';
    for (int i = 0, n = v.size(); i < n; i++) out << v[i] << (i == n - 1 ? "" : ", ");
    return out << ']';
}
template <class T1, class T2> ostream& operator<< (ostream& out, const pair<T1, T2>& p) {
    return out << '(' << p.first << ", " << p.second << ')';
}
template <class T1, class T2> istream& operator>> (istream& in, pair<T1, T2>& p) {
    return in >> p.first >> p.second;
}
#undef assert
#ifdef SPN_LOCAL
#define assert(x) ((x) ? void() : (cerr << "Assertion Failed on Line " << __LINE__ << endl, exit(0)))
void _o(auto&& ...x) {int f = 1; ((cerr << (f ? "" : ", ") << x, f = 0), ...);}
#define mdebug(...) (cerr << "On Line " << __LINE__ << ": {" << #__VA_ARGS__ << "} = [", _o(__VA_ARGS__), cerr << "]\n")
#define debug(x) (cerr << "On Line " << __LINE__ << ": " << #x << " = " << (x) << endl)
#else
#define assert(x) void()
#define mdebug(...) void()
#define debug(x) void()
#endif // SPN_LOCAL

/*
星图铺就的,未必是归途。
但有人循着它,便不算迷路。
*/

const int N = 100;
int num, ans, cur[N];
bitset<N> a[N], b[N];
void init(int c, int t) {num = c;}

mt19937 rand32(random_device{}());
vector<vector<int>> way, away;

namespace G {
    int n, k, p, m, c;
    struct Bitset {
        std::vector<uint64_t> b;
        Bitset(int n) {b.resize((n + 63) >> 6);}
        void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
        void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
        int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
        void operator^=(const Bitset &B) {
            for (size_t i = 0; i < b.size(); i++)
                b[i] ^= B.b[i];
        }
        int count() {
            int r = 0;
            for (size_t i = 0; i < b.size(); i++)
                r += __builtin_popcountll(b[i]);
            return r;
        }
    };
    std::vector<Bitset> B, C;
    void init() {
        m = 0;
        c = -1;
        B.assign(n, n);
    }
    void add(int u, int v) {
        B[--u].set(--v);
    }
    int invert(const std::vector<int> &s) {
        m++;
        Bitset F(n);
        for (int i = 0; i < k; i++) {
            F.set(s[i] - 1);
        }
        for (int i = 0; i < n; i++)
            if (F.ask(i)) {
                F.reset(i);
                B[i] ^= F;
            }
        int r = 0;
        for (int i = 0; i < n; i++)
            r += B[i].count();
        return r;
    }
}

void dfs(int step, int n, int k) {
    if (step > k) {
        way.emplace_back(cur + 1, cur + k + 1);
        return;
    }
    for (int i = cur[step - 1] + 1; i <= n; i++) cur[step] = i, dfs(step + 1, n, k);
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    G::n = n, G::k = k, G::p = p, G::init();
    for (int i = 0; i < m; i++) G::add(u[i], v[i]);
    G::C = G::B;
    ans = 0;
    for (int i = 0; i < n; i++) ans += G::B[i].count();
    way.clear(), away.clear(), dfs(1, n, k);
    // debug(way.size());
    int T = 1e6;
    clock_t st = clock();
    while (1.0 * (clock() - st) / CLOCKS_PER_SEC < 0.3) {
        G::B = G::C;
        bitset<N> f;
        for (int i = 0; i < (int) way.size(); i++) {
            int now = G::invert(way[i]);
            if (now > ans) {
                ans = now;
                away = vector<vector<int>>(way.begin(), way.begin() + i + 1); 
            }
        }
        shuffle(way.begin(), way.end(), rand32);
    }
    report(ans);
    // debug(away);
    for (auto& i : away) invert(i);
}

// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static -DSPN_LOCAL
// g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -DSPN_LOCAL -fsanitize=address,undefined
