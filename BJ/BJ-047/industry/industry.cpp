#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 1e5 + 5;

int c, n, m, d[100005];
vector<int> v[100005];
int dep[N], f[N][20];

void dfs(int x, int fa) {
    dep[x] = dep[fa] + 1;
    f[x][0] = fa;
    for (int i = 1; i <= 18; i++)
        f[x][i] = f[f[x][i - 1]][i - 1];
    for (int y : v[x]) {
        if (y == fa) continue;
        dfs(y, x);
    }
}

int lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int i = 18; ~i; i--)
        if (dep[f[x][i]] >= dep[y]) x = f[x][i];
    if (x == y) return x;
    for (int i = 18; ~i; i--)
        if (f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
    return f[x][0];
}

int val[N];

void dfs1(int x, int fa) {
    val[x] = 0;
    if (v[x].size() == 1 && fa > 0) {
        val[x] = 1;
        return;
    }
    for (int y : v[x]) {
        if (y == fa) continue;
        dfs1(y, x);
        val[x] += val[y] * 2;
    }
}

int mx[N], sz[N];
vector<int> sss[N];

bool cmp(int x, int y) {
    return x > y;
}

void dfs2(int x, int fa) {
    mx[x] = 0, sz[x] = 1;
    sss[x].clear();
    for (int y : v[x]) {
        if (y == fa) continue;
        dfs2(y, x);
        mx[x] = max(mx[x], mx[y] + 1);
        sss[x].push_back(mx[y]);
        sz[x] += sz[y];
    }
    sort(sss[x].begin(), sss[x].end(), cmp);
}

bool gr(int x, int y) {
    for (int i = 0; i < min(sss[x].size(), sss[y].size()); i++) {
        if (sss[x][i] > sss[y][i]) return true;
        if (sss[x][i] < sss[y][i]) return false;
    }
    return (sss[x].size() > sss[y].size());
}

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin >> c >> n;
    if (c == 1) {
        for (int i = 1, x, y; i < n; i++) {
            cin >> x >> y;
            d[x]++, d[y]++;
        }
        int rt = 0;
        for (int i = 1; i <= n; i++)
            if (d[i] == n - 1) rt = i;
        cin >> m;
        while (m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            vector<int> vs, vt;
            if (!ox) vs.push_back(s);
            else {
                if (s == t) vs.push_back(s);
                else {
                    vs.push_back(s), vs.push_back(t);
                    if (s != rt && t != rt) vs.push_back(rt);
                }
            }
            if (!oy) vt.push_back(t);
            else {
                if (s == t) vt.push_back(s);
                else {
                    vt.push_back(s), vt.push_back(t);
                    if (s != rt && t != rt) vt.push_back(rt);
                }
            }
            int ans = 0;
            for (int x : vs)
                for (int y : vt) {
                    if (r == 1) {
                        if (y == x) ans++;
                    }
                    if (r == 2) {
                        if (x == rt) ans++;
                        else if (y == rt || y == x) ans++;
                    }
                    if (r >= 3) ans++;
                }
            cout << ans << '\n';
        }
    }
    if (c == 2) {
        for (int i = 1, x, y; i < n; i++) {
            cin >> x >> y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        cin >> m;
        dfs(1, 0);
        for(int i = 1; i <= m; i++){
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            if (ox == 0 && oy == 0) cout << (s == t) << '\n';
            else if (ox == 0 || oy == 0) cout << "1\n";
            else {
                int anc = lca(s, t);
                //if(i==99694)cout<<dep[s]<<" "<<dep[t]<<" "<<dep[anc]<<endl;
                cout << dep[s] + dep[t] - dep[anc] - dep[anc] + 1 << '\n';
            }
        }
    }
    if (c >= 7 && c <= 8) {
        for (int i = 1, x, y; i < n; i++) {
            cin >> x >> y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        cin >> m;
        while (m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            dfs2(s, 0);
            //cout << val[s] << endl;
            int rk = 1;
            for (int i = 1; i <= n; i++)
                if (mx[i] > mx[t] || (mx[i] == mx[t] && gr(i, t))) rk++;
            cout << (rk <= r) << '\n';
        }
    }
    if (c >= 5 && c <= 6) {
        for (int i = 1, x, y; i < n; i++) {
            cin >> x >> y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        cin >> m;
        while (m--) {
            int s, t, ox, oy, r;
            cin >> s >> t >> ox >> oy >> r;
            dfs1(s, 0);
            //cout << val[s] << endl;
            int rk = 1;
            for (int i = 1; i <= n; i++)
                if (val[i] > val[t]) rk++;
            cout << (rk <= r) << '\n';
        }
    }
    return 0;
}