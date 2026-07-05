#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using ull = unsigned long long;
using pii = pair<int, int>;
const int N = 1e5 + 5, LOGN = 17;

template<typename T> void chk_min(T &x, const T &y) { x = x < y ? x : y; }
template<typename T> void chk_max(T &x, const T &y) { x = x < y ? y : x; }
template<typename T> T lowbit(T x) { return x & -x; }

int tid, n, m;
int stmp, dfn[N], dep[N];
vector<int> T[N];

struct ST {
    int f[LOGN][N];
    int get(int x, int y) { return dfn[x] < dfn[y] ? x : y; }
    void build() {
        for (int i = 1; 1 << i <= n; ++i)
            for (int j = 1; j <= n - (1 << i) + 1; ++j)
            f[i][j] = get(f[i - 1][j], f[i - 1][j + (1 << i - 1)]);
    }
    int query(int l, int r) {
        int k = 31 ^ __builtin_clz(r - l + 1);
        return get(f[k][l], f[k][r - (1 << k) + 1]);
    }
} st;

int lca(int x, int y) {
    if (x == y) return x;
    if (dfn[x] > dfn[y]) swap(x, y);
    return st.query(dfn[x] + 1, dfn[y]);
}

int dist(int x, int y) { return dep[x] + dep[y] - dep[lca(x, y)] * 2; }

void dfs(int x, int fx) {
    st.f[0][dfn[x] = ++stmp] = fx;
    for (int y : T[x]) if (y != fx) dep[y] = dep[x] + 1, dfs(y, x);
}

namespace BF1 {
    void solve() {
        int rt = 0;
        for (int i = 1; i <= n; ++i) if (T[i].size() == n - 1) { rt = i; break; }
        cerr << "???\n";
        while (m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            int u1 = s, v1 = ox ? t : s, d1 = dist(u1, v1);
            int u2 = t, v2 = oy ? s : t, d2 = dist(u2, v2);
            if (r == 1) {
                if (!ox && !oy) cout << "0\n";
                else if (ox && oy) cout << dist(s, t) << '\n';
                else cout << "1\n";
            } else if (r == 2) {
                bool flag = 0;
                int ans = 0;
                if (dist(u1, rt) + dist(rt, v1) == d1) flag = 1, ans = d2 + 1;
                if (dist(u2, rt) + dist(rt, v2) == d2) ans += d1 + 1 - flag;
                if (ox && !oy) ans += t != rt;
                else if (!ox && oy) ans += s != rt;
                else if (ox && oy) ans += d1 + 1 - flag;
                cout << ans << '\n';
            } else {
                cout << (ull)(d1 + 1) * (d2 + 1) << '\n';
            }
        }
    }
}

namespace BF2 {
    void solve() {
        while (m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (!ox && !oy) cout << "0\n";
            else if (ox && oy) cout << dist(s, t) << '\n';
            else cout << "1\n";
        }
    }
}

namespace BF3 {
    void solve() {
        while (m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (s == t) cout << "1\n";
            else cout << "0\n";
        }
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> tid >> n;
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v; 
        T[u].emplace_back(v), T[v].emplace_back(u);
    }
    dfs(1, 0), st.build();
    cin >> m;
    if (tid == 1) BF1::solve();
    else if (tid == 2) BF2::solve();
    else BF3::solve();
    return 0;
}