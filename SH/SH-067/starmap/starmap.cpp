#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
int N, K, P;
int vis[1 << 21];
int bnd(int x, int y) {
    if (x > y) swap(x, y);
    return (2 * N - x) * (x - 1) / 2 + y - x - 1;
}
int ans, cnt;
vector<vector<int>> ch, chans;
void dfs(int num, int s);
void dfst(int num, int pos, int pre, int now, int lst) {
    if (pos > K) {
        ch.push_back({});
        for (int i = 1; i <= N; i ++) if (now >> i - 1 & 1) ch.back().push_back(i);
        // for (auto it: ch.back()) cout << it << ' ';
        // cout << endl;
        int nw = pre;
        for (int i = 1; i <= N; i ++) if (now >> i - 1 & 1) for (int j = i + 1; j <= N; j ++) if (now >> j - 1 & 1) nw ^= 1 << bnd(i, j);
        dfs(num, nw);
        ch.pop_back();
        return;
    }
    if (lst >= N) return;
    for (int i = lst + 1; i <= N; i ++) dfst(num, pos + 1, pre, now | 1 << i - 1, i);
}
void dfs(int num, int s) {
    if (ans == N * (N - 1) / 2) return;
    // cerr << ans << '|';
    if (num > P) return;
    // if (cnt > 100000) return;
    // cnt ++;
    if (~vis[s] && vis[s] <= num) return;
    vis[s] = num;
    if (ans < __builtin_popcount(s)) {
        ans = __builtin_popcount(s);
        chans = ch;
    }
    // cerr << '|';
    dfst(num + 1, 1, s, 0, 0);
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    cnt = 0;
    ans = 0;
    chans.clear();
    ch.clear();
    memset(vis, -1, sizeof(vis));
    N = n, K = k, P = p;
    int s0 = 0;
    // for (int i = 1; i <= n; i ++) for (int j = i + 1; j <= n; j ++) cerr << '^' << i << ' ' << j << ' ' << bnd(i, j) << '\n';
    for (int i = 0; i < m; i ++) s0 |= 1 << bnd(u[i], v[i]);
    dfs(0, s0);
    report(ans);
    for (auto it: chans) invert(it);
}

//

// namespace grader {
//     int n, k, p, m, c;
//     struct Bitset {
//         std::vector<uint64_t> b;
//         Bitset(int n) {b.resize((n + 63) >> 6);}
//         void set(int x) {b[x >> 6] |= 1ull << (x & 63);}
//         void reset(int x) {b[x >> 6] &= ~(1ull << (x & 63));}
//         int ask(int x) {return b[x >> 6] >> (x & 63) & 1;}
//         void operator^=(const Bitset &B) {
//             for (size_t i = 0; i < b.size(); i++)
//                 b[i] ^= B.b[i];
//         }
//         int count() {
//             int r = 0;
//             for (size_t i = 0; i < b.size(); i++)
//                 r += __builtin_popcountll(b[i]);
//             return r;
//         }
//     };
//     std::vector<Bitset> B;
//     void ensure(bool expr) {
//         if (!expr) {
//             std::cout << "Invalid operation." << std::endl;
//             exit(0);
//         }
//     }
//     void init() {
//         m = 0;
//         c = -1;
//         B.assign(n, n);
//     }
//     void add(int u, int v) {
//         B[--u].set(--v);
//     }
//     void report(int c) {
//         ensure(grader::c == -1);
//         ensure(0 <= c and c <= n * (n - 1) / 2);
//         grader::c = c;
//     }
//     void invert(const std::vector<int> &s) {
//         // for (auto it: s) cout << it << ' ';
//         // cout << endl;
//         ensure(c != -1);
//         // cerr << '<';
//         ensure(static_cast<int>(s.size()) == k);
//         // cerr << '>';
//         ensure(m < p);
//         m++;
//         Bitset F(n);
//         for (int i = 0; i < k; i++) {
//             ensure(1 <= s[i] and s[i] <= n and !F.ask(s[i] - 1));
//             F.set(s[i] - 1);
//         }
//         for (int i = 0; i < n; i++)
//             if (F.ask(i)) {
//                 F.reset(i);
//                 B[i] ^= F;
//             }
//     }
//     void output() {
//         int r = 0;
//         for (int i = 0; i < n; i++)
//             r += B[i].count();
//         std::cout << c << ' ' << (r == c) << std::endl;
//     }
// }
// void report(int c) {
//     grader::report(c);
// }
// void invert(std::vector<int> s) {
//     grader::invert(s);
// }

// signed main() {
//     // freopen("starmap2.in", "r", stdin);
//     int c, t;
//     std::cin >> c >> t;
//     int p = clock();
//     init(c, t);
//     for (int i = 1; i <= t; i++) {
//         int n, m, k, p;
//         std::cin >> n >> m >> k >> p;
//         grader::n = n;
//         grader::k = k;
//         grader::p = p;
//         std::vector<int> u(m), v(m);
//         grader::init();
//         for (int j = 0; j < m; j++)
//             std::cin >> u[j] >> v[j], grader::add(u[j], v[j]);
//         starmap(n, m, k, p, u, v);
//         grader::output();
//     }
//     cerr << clock() - p;
//     return 0;
// }
// /*
// 0 3
// 4 2 2 20
// 1 2
// 2 3
// 6 1 3 20
// 1 2
// 7 0 2 23
// */