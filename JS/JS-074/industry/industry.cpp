#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;

vector <int> G[N], F[N];

int c, n, m, s, t, ox, oy, r;
int dep[N], fa[N][20], id[N], rk[N];

void dfs(int u, int dad) {
    fa[u][0] = dad;
    dep[u] = dep[dad] + 1;
    for(int i = 1; i < 20; i++) fa[u][i] = fa[fa[u][i - 1]][i - 1];
    for(int v : G[u]) {
        if(v == dad) continue;
        dfs(v, u);
    }
}

int lca(int u, int v) {
    if(dep[u] < dep[v]) swap(u, v);
    for(int i = 19; i >= 0; i--)
        if(dep[fa[u][i]] >= dep[v])
            u = fa[u][i];
    if(u == v) return u;
    for(int i = 19; i >= 0; i--)
    if(fa[u][i] != fa[v][i]) {
        u = fa[u][i];
        v = fa[v][i];
    }
    return fa[u][0];
}

bool Comp(int u, int v) { // u > v ? 1 : 0
    if(F[u].size() == 0 && F[v].size() == 0) return 0; //u = v
    if(F[u].size() == 0) return 0;//u < v
    if(F[v].size() == 0) return 1;//u > v
    for(int i = 0; i < min(F[u].size(), F[v].size()); i++) {
        if(Comp(F[u][i], F[v][i])) return 1;
        if(Comp(F[v][i], F[u][i])) return 0;
    }
    if(F[u].size() > F[v].size()) return 1;
    return 0;
}

void dfs2(int u, int dad) {
    for(int v : G[u]) {
        if(v == dad) continue;
        F[u].push_back(v);
        dfs2(v, u);
    }
    if(F[u].size()) sort(F[u].begin(), F[u].end(), Comp);
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(0);
    cin >> c;
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    if(c == 2) dfs(1, 0);
    int x = 0;
    for(int i = 1; i <= n; i++)
        if(G[i].size() > 1) x = i;

    cin >> m;
    while(m--) {
        cin >> s >> t >> ox >> oy >> r;
        if(c == 1) {
            vector <int> S, T;
            if(ox == 0) {
                S = {s};
            }
            else {
                if(s == t) S = {s};
                else if(s == x || t == x) S = {s, t};
                else S = {s, x, t};
            }
            if(oy == 0) {
                T = {t};
            }
            else {
                if(s == t) T = {s};
                else if(s == x || t == x) T = {s, t};
                else T = {s, x, t};
            }
            int cnt = 0;
            for(int a : S) {
                for(int b : T) {
                    int rk = 0;
                    if(a == x) {
                        if(b == x) rk = 1;
                        else rk = 2;
                    }
                    else {
                        if(b == a) rk = 1;
                        else if(b == x) rk = 2;
                        else rk = 3;
                    }
                    if(rk <= r) cnt++;
                }
            }
            cout << cnt << '\n';
        }
        else if(c == 2) {
            if(ox == 0 && oy == 0) {
                cout << (s == t) << '\n';
            }
            else if(ox == 0 || oy == 0) {
                cout << 1 << '\n';
            }
            else {
                cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << '\n';
            }
        }
        else if(c == 5 || c == 6) {
            for(int i = 1; i <= n; i++) F[i].clear();
            dfs2(s, 0);
            for(int i = 1; i <= n; i++) id[i] = i;
            sort(id + 1, id + n + 1, Comp);
            for(int i = 1; i <= n; i++) {
                if(i == 1 || Comp(id[i - 1], id[i])) rk[id[i]] = i;
                else rk[id[i]] = rk[id[i - 1]];
            }
            cout << (rk[t] <= r) << '\n';
        }
        else cout << '\n';
    }
    return 0;
}
