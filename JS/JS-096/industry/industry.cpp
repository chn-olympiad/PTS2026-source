#include <bits/stdc++.h>
using namespace std;
#define N 100005
vector<int> g[N];
int n, m;
void work1() {
    int rt;
    for(int i = 1; i <= n; i++) if((int)(g[i].size()) == n-1) rt = i;
    while(m--) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if(ox == 0) {
            if(oy == 0) {
                if(s == rt) {
                    if(t == rt) cout << (r >= 1) << '\n';
                    else cout << (r >= 2) << '\n';
                }
                else {
                    if(t == s) cout << (r >= 1) << '\n';
                    else if(t == rt) cout << (r >= 2) << '\n';
                    else cout << (r >= 3) << '\n';
                }
            }
            else {
                if(s == t) cout << (r >= 1) << '\n';
                else if(s == rt || t == rt) cout << (r >= 1)+(r >= 2) << '\n';
                else cout << (r >= 1)+(r >= 2)+(r >= 3) << '\n';
            }
        }
        else {
            if(oy == 0) {
                if(s == rt) {
                    if(t == rt) cout << (r >= 1) << '\n';
                    else cout << (r >= 1)+(r >= 2) << '\n';
                }
                else {
                    if(t == rt) cout << (r >= 1)+(r >= 2) << '\n';
                    else cout << (r >= 1)+(r >= 2)+(r >= 3) << '\n';
                }
            }
            else {
                if(s == t) cout << (r >= 1) << '\n';
                else if(s == rt || t == rt) cout << 2*((r >= 1)+(r >= 2)) << '\n';
                else cout << 2*((r >= 1)+(r >= 2)+(r >= 3))+((r >= 1)+2*(r >= 2)) << '\n';
            }
        }
    }
    return;
}
int fa[N][22], dep[N];
void predfs(int x, int f) {
    dep[x] = dep[fa[x][0] = f]+1;
    for(int i = 1; i < 19; i++) fa[x][i] = fa[fa[x][i-1]][i-1];
    for(int v : g[x]) if(v != f) predfs(v, x);
    return;
}
int Lca(int x, int y) {
    if(dep[x] < dep[y]) swap(x, y);
    for(int i = 18; ~i; i--) if(dep[fa[x][i]] >= dep[y]) x = fa[x][i];
    if(x == y) return x;
    for(int i = 18; ~i; i--) if(fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i];
    return fa[x][0];
}
void work2() {
    predfs(1, 0);
    while(m--) {
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if(ox == 0) {
            if(oy == 0) cout << (s == t) << '\n';
            else cout << "1\n";
        }
        else {
            if(oy == 0) cout << "1\n";
            else cout << dep[s]+dep[t]-2*dep[Lca(s, t)]+1 << '\n';
        }
    }
    return;
}
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int C;
    cin >> C >> n;
    for(int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    cin >> m;
    if(C == 1) work1();
    else if(C == 2) work2();
    return 0;
}