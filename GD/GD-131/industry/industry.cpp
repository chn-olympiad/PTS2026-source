#include <bits/stdc++.h>
#define pb emplace_back
#define pii pair <int, int>
#define chkmx(a, b) (a = max(a, (b)))
#define chkmn(a, b) (a = min(a, (b)))
using namespace std;
const int N = 1e5 + 5, K = 20;
int n, q, cnt[N], f[N][K], d[N];
vector <int> edge[N];
void dfs(int p, int fa){
    f[p][0] = fa, d[p] = d[fa] + 1;
    for (int i = 1; i < K; i ++)
        f[p][i] = f[f[p][i - 1]][i - 1];

    for (auto to : edge[p]) if (to != fa){
        dfs(to, p);
    }
}
int LCA(int x, int y){
    if (d[x] < d[y]) swap(x, y);
    for (int k = K - 1; k >= 0; k --) if (d[f[x][k]] >= d[y]) x = f[x][k];
    if (x == y) return x;
    for (int k = K - 1; k >= 0; k --) if (f[x][k] != f[y][k]) x = f[x][k], y = f[y][k];
    return f[x][0];
}
vector <int> con[N];
int cmp(int a, int b){
    for (int i = 0; i < min(con[a].size(), con[b].size()); i ++){
        int g = cmp(con[a][i], con[b][i]);
        if (g > 0) return 1;
        if (g < 0) return -1;
    }
    if (con[a].size() > con[b].size()) return 1;
    if (con[b].size() > con[a].size()) return -1;
    return 0;
}
void cul(int p, int fa){
    for (auto to : edge[p]) if (to != fa){
        cul(to, p);
        con[p].pb(to);
    }
    sort(con[p].begin(), con[p].end(), [](int a, int b){return cmp(a, b) > 0;});
}
signed main(){
    cin.tie(0)->sync_with_stdio(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c, rt = -1;
    cin >> c >> n;
    for (int i = 1; i < n; i ++){
        int u, v; cin >> u >> v, edge[u].pb(v), edge[v].pb(u), cnt[u] ++, cnt[v] ++;
        if (cnt[u] > 1) rt = u;
        if (cnt[v] > 1) rt = v;
    }
    dfs(1, 0);
    cin >> q;
    while (q --){
        int s, t, ox, oy, r, ret = 0; cin >> s >> t >> ox >> oy >> r;
        if (c == 1){
            vector <int> x, y;
            if (ox){
                x.pb(s);
                if (t != s) x.pb(t);
                if (s != rt && t != rt) x.pb(rt);
            }else x.pb(s);
            if (oy){
                y.pb(s);
                if (t != s) y.pb(t);
                if (s != rt && t != rt) y.pb(rt);
            }else y.pb(t);
            for (auto p : x){
                for (auto to : y){
                    if (p == to || (p == rt || to == rt) && r > 1 || (p != rt && to != rt) && r > 2) ret ++;
                }
            }
        }
        if (c == 2){
            if (ox == 0 && oy == 0 && s != t) ret = 0;
            else if (ox == 0 || oy == 0) ret = 1;
            else ret = d[s] + d[t] - 2 * d[LCA(s, t)] + 1;
        }
        if (c >= 5 && c <= 11){
            for (int i = 1; i <= n; i ++) con[i].clear();
            cul(s, 0);
            for (int i = 1; i <= n; i ++) if (i != t){
                if (cmp(i, t) > 0) ret ++;
            }
            ret = (ret + 1 <= r);
        }
        cout << ret << '\n';
    }
    return 0;
}
