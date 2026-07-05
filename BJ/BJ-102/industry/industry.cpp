# include <bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
int n, c;
vector <int> vec[MAXN];
int dep[MAXN];
int f[MAXN][25];
void dfs(int u, int fa) {
    // cout << u << endl ;
    f[u][0] = fa;
    dep[u] = dep[fa] + 1;
    for (int i =1; i <= 20; i++) f[u][i] = f[f[u][i - 1]][i - 1];
    for (int v : vec[u]) {
        if (v == fa) continue;
        // cout << v << endl ;
        dfs(v, u);
    }
}
int lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int i = 20; i >= 0; i--) {
        if (dep[f[u][i]] >= dep[v]) u = f[u][i];
    }
    if (u == v) return u;
    for (int i = 20; i >= 0; i--) {
        if (f[u][i] != f[v][i]) u = f[u][i], v = f[v][i];
    }
    return f[u][0];
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        vec[u].push_back(v);
        vec[v].push_back(u);
    }
    // cout << vec[1].size() << " " << vec[1][0] << endl ;
    if (c == 1) {
        int x = 0;
        for (int i = 1; i <= n; i++) {
            if (vec[i].size() > vec[x].size()) x = i;
        }
        // cout << x << endl ;
        // return 0;
        int m;
        cin >> m;
        // m = 1;
        for (int i =1; i <= m; i++) {
            int s, t, o1, o2, r;
            cin >> s >> t >> o1 >> o2 >> r;
            // if (i == 99788) 
            // cerr << s << " " << t << " " << o1 << " " << o2 << " " << r<< endl ;
            vector <int> T, S;
            if (o1) {
                S.push_back(s);
                if (s != t)
                S.push_back(t);
                if (s != x && t !=x && s != t) S.push_back(x);
            } else S.push_back(s);
            if (o2) {
                T.push_back(s);
                if (s != t)
                T.push_back(t);
                if (s != x && t !=x && s != t) T.push_back(x);
            } else T.push_back(t);
            int ans = 0;
            for (int a : S) {
                for (int b : T) {
                    int rk;
                    if (a == x) {
                        if (b == x) rk = 1;
                        else rk = 2;
                    } else {
                        if (b == a) rk = 1;
                        else if (b == x) rk = 2;
                        else rk = 3;
                    }
                    // if (i == 99788) cerr << a << " " << b << " " << rk << endl ; 
                    ans += (rk <= r);
                }
            }
            cout << ans << endl ;
        }
    } else if (c == 2) {
        dfs(1, 0);
        // cout << dep[2] << " " << f[2][0] << endl ;
        // cout << lca(1, 2) << endl ;
        // return 0;
        int m;
        cin >> m;
        // m = 1;
        for (int i =1; i <= m; i++) {
            int s, t, o1, o2, r;
            cin >> s >> t >> o1 >> o2 >> r;
            // if (i == m) cerr << s << " " << t << " " << o1 << " "<< o2 << " " << r << endl ;
            if (o1 == 0) {
                if (o2 == 0) cout << (s == t) << endl ;
                else cout << 1 << endl ;
            } else {
                if (o2 == 0) cout << 1 << endl ;
                else cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1<< endl ;
            }
        }
    }
    return 0;
}