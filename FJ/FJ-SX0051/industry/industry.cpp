#include <bits/stdc++.h>
#define ll long long
#define rep(i, l, r) for (int i = (l); i <= (r); ++i)
#define per(i, r, l) for (int i = (r); i >= (l); --i)
#define fs first
#define sc second

using namespace std;
using pii = pair<int, int>;

const int maxn = 1e6 + 10;

int Tid, n, m;
vector<int> tr[maxn];
string f[maxn];
int p[maxn];

void dfs(int u, int fa) {
    p[u] = fa;
    vector<string> b;
    for (int v : tr[u]) {
        if (v == fa) continue;
        dfs(v, u);
        b.push_back(f[v]);
    }
    sort(b.begin(), b.end());
    f[u] = "(";
    for (string i : b) f[u] += i;
    f[u] += ")";
}

int rk(int y) {
    int c = 1;
    rep(u, 1, n) if (f[u] < f[y]) ++c;
    return c;
}

int vis[maxn];

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> Tid >> n;
    rep(i, 1, n - 1) {
        int u, v; cin >> u >> v;
        tr[u].push_back(v), tr[v].push_back(u);
    }
    cin >> m;
    if (Tid == 2) {
        dfs(1, 0);
        while (m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (ox == 0 && oy == 0) {
                cout << (s == t) << endl;
            } else if (ox + oy == 1) {
                cout << 1 << endl;
            } else {
                int x = s, y = t, ans = 1;
                while (s) ++vis[s], s = p[s];
                while (t) ++vis[t], t = p[t];
                s = x, t = y;
                while (s) ans += (vis[s] == 1), s = p[s];
                while (t) ans += (vis[t] == 1), t = p[t];
                s = x, t = y;
                while (s) --vis[s], s = p[s];
                while (t) --vis[t], t = p[t];
                cout << ans << endl;
            }
        }
        return 0;
    }
    while (m--) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        dfs(s, 0);
        cout << (rk(t) <= r) << endl;
    }
    return 0;
}
