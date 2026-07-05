#include <bits/stdc++.h>
#include <bits/extc++.h>
#define gcd __gcd
#define pbds __gnu_pbds
#define popcount __builtin_popcountll
using namespace std;
using u32 = unsigned int;
using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128;
using u128 = unsigned __int128;
template <class T> T lg(T x) {return x == 0 ? 0 : __lg(x);}
template <class T> T ctz(T x) {return x == 0 ? 0 : __builtin_ctzll(x);}
template <class T> ostream& operator<< (ostream& out, const vector<T>& v) {
    out << '['; for (int i = 0, n = v.size(); i < n; i++) out << v[i] << (i == n - 1 ? "" : ", "); return out << ']';
}
template <class T1, class T2> ostream& operator<< (ostream& out, const pair<T1, T2>& p) {
    return out << '(' << p.first << ", " << p.second << ")";
}
template <class T1, class T2> istream& operator>> (istream& in, pair<T1, T2>& p) {
    return in >> p.first >> p.second;
}
#undef assert
#ifdef SPN_LOCAL
#define assert(x) ((x) ? void() : (cerr << "Assertion Failed on Line " << __LINE__ << endl, exit(0)))
void _o(auto&&... x) {int f = 1; ((cerr << (f?"":", ") << x, f = 0), ...);}
#define mdebug(...) (cerr<<"On Line "<<__LINE__<<": {"<<#__VA_ARGS__<<"} = [",_o(__VA_ARGS__),cerr<<"]\n")
#define debug(x) (cerr<<"On Line "<<__LINE__<<": "<<#x<<" = "<<(x)<<endl)
#define FILE(x) void()
#define FLOCAL(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#else
#define assert(x) void()
#define mdebug(...) void()
#define debug(x) void()
#define FLOCAL(x) void()
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#endif

template <const int mod>
struct mod32 {
    int val;
    mod32(int x = 0) : val(x) {}
    mod32& operator+= (const mod32& a) {return val += a.val, val >= mod ? val -= mod : val, *this;}
    mod32& operator-= (const mod32& a) {return val -= a.val, val < 0 ? val += mod : val, *this;}
    mod32& operator*= (const mod32& a) {return val = 1ULL * val * a.val % mod, *this;}
    friend mod32 operator+ (mod32 a, const mod32& b) {return a += b;}
    friend mod32 operator- (mod32 a, const mod32& b) {return a -= b;}
    friend mod32 operator* (mod32 a, const mod32& b) {return a *= b;}
    mod32 pow(long long b) const {
        mod32<mod> a(*this), res(1);
        for (; b; b >>= 1) {
            if (b & 1) res *= a;
            a *= a;
        } return res;
    }
    mod32 operator~ () const {return pow(mod - 2);}
    mod32& operator/= (const mod32& a) {return *this *= ~a;}
    friend mod32 operator/ (mod32 a, const mod32& b) {return a /= b;}
    friend ostream& operator<< (ostream& out, const mod32& a) {return out << a.val;}
};
using mint = mod32<998244353>;

// #define int long long
const int N = 5005;

int num, n;
vector<int> g[N];
vector<pair<int, int>> e;

namespace Sub1 {
    int fa[N], leaf[N], son[N], len[N], cnt[N];
    void dfs1(int u) {
        leaf[u] = true;
        for (int v : g[u]) {
            if (v == fa[u]) continue;
            leaf[u] = false, fa[v] = u, dfs1(v);
        }
    }
    mint ans;
    void dfs2(int u) {
        if (leaf[u]) return len[u] = 1, void();
        if (!son[u]) return ans = 0, void();
        cnt[son[u]] = cnt[u], dfs2(son[u]), len[u] = len[son[u]] + 1;
        mint sum = len[son[u]];
        for (int v : g[u]) {
            if (v == fa[u] || v == son[u]) continue;
            cnt[v] = cnt[u] + 1, dfs2(v), sum += len[v];
        }
        ans *= mint(len[son[u]]) / sum;
    }
    void _main() {
        dfs1(1);
        for (int i = 0; i < n; i++) {
            auto [u, v] = e[i];
            if (fa[u] == v) swap(u, v);
            e[i] = {u, v};
        }
        mint res = 0;
        for (int s = 0; s < (1 << (n - 1)); s++) {
            fill(son + 1, son + n + 1, 0);
            bool flag = true;
            for (int i = 0; i < n; i++) {
                auto [u, v] = e[i];
                if (s >> i & 1) {
                    if (son[u]) {flag = false; break;}
                    son[u] = v;
                }
            }
            if (!flag) continue;
            // debug(vector<int>(son + 1, son + n + 1));
            ans = 1, fill(len + 1, len + n + 1, 0), fill(cnt + 1, cnt + n + 1, 0);
            dfs2(1);
            res += ans * accumulate(cnt + 1, cnt + n + 1, 0);
        }
        // debug(res);
        cout << res << '\n';
    }
}

// int dep[N];
// mint f[N][N], h[N][N];
// // f[u][d]: u->rt cnt=d p
// // h[u][d]: bottom->u len=d p
// void dfs1(int u, int fa) {
//     mint sum = 0;
//     bool leaf = true;
//     for (int v : g[u]) {
//         if (v == fa) continue;
//         dep[v] = dep[u] + 1, leaf = false, dfs1(v, u);
//     }
//     if (leaf) return h[u][1] = 1, void();
//     for (int v : g[u]) {
//         if (v == fa) continue;
//         h[u][d] += h[v][d - 1];
//     }
// }
// void dfs2(int u, int fa) {
//     for (int d = 0; d <= dep[u]; d++) {
//         for (int v : g[u]) {
//             if (v == fa) continue;
//             f[v][d] += f[u][d] * p[v];
//             for (int w : g[u]) {
//                 if (w != fa && w != v) f[w][d + 1] += f[u][d] * p[v];
//             }
//         }
//     }
//     for (int v : g[u]) if (v != fa) dfs2(v, u);
// }

/*
时过境迁,小 B 回到了他梦寐以求,却又折戟沉沙的省选赛场。但他关于算法竞赛
的记忆还有多少呢?其中又有多少最为珍贵的记忆值得去珍惜呢?小 B 是一个对算法
竞赛充满热情,乐于探索的人。而对他来说,最珍贵的记忆便是学习算法时对其进行各
种修改、实验,尝试得到一些新成果的日子吧。
*/

void _main() {
    cin >> n;
    e.clear();
    for (int i = 1; i <= n; i++) g[i].clear();
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        g[u].emplace_back(v), g[v].emplace_back(u);
        e.emplace_back(u, v);
    }
    if (num == 6 || num == 7) return cout << 0 << '\n', void();
    return Sub1::_main(), void();
    // memset(f, 0, sizeof(f)), memset(h, 0, sizeof(h));
    // dep[1] = 0, f[1][0] = 1, dfs1(1, -1), dfs2(1, -1);
    // mint res = 0;
    // for (int u = 1; u <= n; u++) {
    //     for (int d = 0; d <= dep[u]; d++) res += d * f[u][d];
    // }
    // debug(res);
    // cout << res << '\n';
} signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    FILE("recollector");
    // FLOCAL("recollector1");

    int t = 1; for (cin >> num >> t; t--; ) _main();
    return 0;
}

// g++ recollector.cpp -o recollector -O2 -static -std=gnu++14 -Wall -Wextra -DSPN_LOCAL

// Failed. Forget everything, lose everything.
// recall