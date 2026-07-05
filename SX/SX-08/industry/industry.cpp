#include <bits/stdc++.h>
#include <bits/extc++.h>
#define gcd __gcd
#define pbds __gnu_pbds
#define popcount __builtin_popcountll
using namespace std;
using u32 = unsigned int;
using u64 = unsigned long long;
using u128 = unsigned __int128;
using i64 = long long;
using i128 = __int128;
template <class T> T lg(T x) {return x == 0 ? 0 : __lg(x);}
template <class T> T ctz(T x) {return x == 0 ? 0 : __builtin_ctzll(x);}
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
#define FILE(x) void()
#define FLOCAL(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#else
#define assert(x) void()
#define mdebug(...) void()
#define debug(x) void()
#define FLOCAL(x) void()
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#endif // SPN_LOCAL

// #define int long long
const int N = 1e5 + 5;

int num, n, q;
vector<int> e[N];

namespace Sub1 {
    int rt;
    vector<int> calc(int u, int v, int type, int w) {
        if (type == 0) {
            if (w == 0) return {u};
            return {v};
        }
        if (u == v) return {u};
        if (u == rt || v == rt) return {u, v};
        return {u, rt, v};
    }
    int check(int x, int y) {
        if (x == y) return 1;
        if (x == rt) return 2;
        if (y == rt) return 2;
        return 3;
    }
    void _main() {
        for (int i = 1; i <= n; i++) {
            if (e[i].size() != 1) rt = i;
        }
        for (int s, t, ox, oy, r; q--; ) {
            cin >> s >> t >> ox >> oy >> r;
            int cnt = 0;
            for (int x : calc(s, t, ox, 0)) {
                for (int y : calc(s, t, oy, 1)) {
                    if (check(x, y) <= r) cnt++;
                }
            }
            cout << cnt << '\n';
        }
    }
}

namespace Sub2 {
    int dn, fa[N], son[N], dep[N], sz[N], top[N], dfn[N];
    void dfs1(int u) {
        sz[u] = 1;
        for (int v : e[u]) {
            if (v == fa[u]) continue;
            fa[v] = u, dep[v] = dep[u] + 1, dfs1(v), sz[u] += sz[v]; 
            if (sz[v] > sz[son[u]]) son[u] = v;
        }
    } 
    void dfs2(int u, int t) {
        dfn[u] = ++dn, top[u] = t;
        if (son[u]) dfs2(son[u], t);
        for (int v : e[u]) {
            if (v != fa[u] && v != son[u]) dfs2(v, v);
        }  
    } 
    int lca(int u, int v) {
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) swap(u, v);
            u = fa[top[u]];
        } return dep[u] < dep[v] ? u : v;
    }
    void _main() {
        dfs1(1), dfs2(1, 1);
        for (int s, t, ox, oy, r; q--; ) {
            cin >> s >> t >> ox >> oy >> r;
            if (ox == 0 && oy == 0) cout << (s == t) << '\n';
            else if (ox == 0 || oy == 0) cout << 1 << '\n';
            else cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << '\n';
        }
    }
}

namespace Sub5 { 
    const int N = 2005;
    int fa[N];
    vector<int> son[N];
    pbds::gp_hash_table<u32, int> mp;
    void dfs1(int u) {
        for (int v : e[u]) {
            if (v == fa[u]) continue;
            fa[v] = u, dfs1(v);
        }
    }
    int compare(int u, int v) {
        if (son[u].empty() || son[v].empty()) {
            if (son[u].empty() && son[v].empty()) return 0;
            return son[u].empty() ? -1 : 1;
        }
        u32 h = (u - 1) * n + v;
        if (mp.find(h) != mp.end()) return mp[h];
        int n = son[u].size(), m = son[v].size();
        for (int i = 0; i < min(n, m); i++) {
            int p = compare(son[u][i], son[v][i]);
            if (p != 0) return mp[h] = p;
        }
        if (n != m) return mp[h] = n < m ? -1 : 1;
        return mp[h] = 0;
    }
    void dfs2(int u) {
        son[u].clear();
        for (int v : e[u]) {
            if (v == fa[u]) continue;
            dfs2(v), son[u].emplace_back(v);
        }
        sort(son[u].begin(), son[u].end(), [&](int u, int v) -> bool {
            return compare(u, v) == 1;
        });
    } 
    void _main() {
        // clock_t st = clock();
        for (int s, t, ox, oy, r; q--; ) {
            cin >> s >> t >> ox >> oy >> r;
            assert(ox == 0 && oy == 0);
            fa[s] = -1, mp.clear(), dfs1(s), dfs2(s);
            int rk = 1;
            for (int i = 1; i <= n; i++) rk += (compare(i, t) == 1);
            cout << (rk <= r) << '\n';
            // mdebug(s, vector<string>(val + 1, val + n + 1));
        }
        // clock_t ed = clock();
        // debug(1.0 * (ed - st) / CLOCKS_PER_SEC);
    }
}

namespace Sub3 {
    set<int> st[N];
    void _main() {
        for (int i = 1; i <= n; i++) st[i] = set<int>(e[i].begin(), e[i].end());
        for (int s, t, ox, oy, r; q--; ) {
            cin >> s >> t >> ox >> oy >> r;
            assert(ox == 0 && oy == 0 && r <= 2);
            if (s == t) cout << 1 << '\n';
            else if (r == 1) cout << 0 << '\n';
            else if (!st[s].count(t)) cout << 0 << '\n';
            else cout << 1 << '\n';
        }
    }
}

void _main() {
    cin >> num >> n;
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        e[u].emplace_back(v), e[v].emplace_back(u);
    }
    cin >> q;
    if (num == 1) return Sub1::_main(), void();
    if (num == 2) return Sub2::_main(), void();
    if (3 <= num && num <= 4) return Sub3::_main(), void();
    if (5 <= num && num <= 8) return Sub5::_main(), void();
} signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr), cout.tie(nullptr);
    // FLOCAL("industry4");
    FILE("industry");

    int t = 1; for (/*cin >> t*/; t--; ) _main();
    return 0;
}

// g++ industry.cpp -o industry -O2 -static -std=gnu++14 -Wall -Wextra -DSPN_LOCAL
// g++ industry.cpp -o industry -O2 -std=gnu++14 -Wall -Wextra -DSPN_LOCAL
// g++ industry.cpp -o industry -O2 -std=gnu++14 -Wall -Wextra -DSPN_LOCAL -fsanitize=address,undefined
// TeamA$2026SX_Day2*AC~
