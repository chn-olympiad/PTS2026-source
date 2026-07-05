#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 12;

int n, c, deg[N], dep[N], fa[N][24];

vector<int> nbr[N];

void dfs(int x, int f){
    fa[x][0] = f; dep[x] = dep[f] + 1;
    for(int i = 1; i <= 20; i ++) fa[x][i] = fa[fa[x][i - 1]][i - 1];
    for(auto ed : nbr[x]){
        if(ed == f) continue;
        dfs(ed, x);
    }
}

int lca(int a, int b){
    if(dep[a] < dep[b]) swap(a, b);
    for(int i = 20; i >= 0; i --){
        if(dep[fa[a][i]] >= dep[b]){
            a = fa[a][i];
        }
    }
    if(a == b) return a;
    for(int i = 20; i >= 0; i --){
        if(fa[a][i] != fa[b][i]){
            a = fa[a][i], b = fa[b][i];
        }
    }
    return fa[a][0];
}

void solve(){
    cin >> c >> n;
    if(c == 1){
        for(int i = 1; i < n; i ++){
            int u, v; cin >> u >> v;
            ++ deg[u], ++ deg[v];
        }
        int pos = 0;
        for(int i = 1; i <= n; i ++) if(deg[i] == n - 1) pos = i;
        int m; cin >> m;
        while(m --){
            int s, t, x, y, r; cin >> s >> t >> x >> y >> r;
            if(s == t){
                if(r > 0) cout << 1 << '\n';
                else cout << 0 << '\n';
            }else{
                vector<int> vecx, vecy;
                if(s == pos || t == pos){
                    vecx.emplace_back(s); vecy.emplace_back(t);
                    if(x) vecx.emplace_back(t);
                    if(y) vecy.emplace_back(s);
                    int Ans = 0;
                    for(auto i : vecx){
                        for(auto j : vecy){
                            if(i == j) ++ Ans;
                            else{
                                if(r > 1) ++ Ans;
                            }
                        }
                    }
                    cout << Ans << '\n';
                }else{
                    vecx.emplace_back(s); vecy.emplace_back(t);
                    if(x) vecx.emplace_back(t), vecx.emplace_back(pos);
                    if(y) vecy.emplace_back(s), vecy.emplace_back(pos);
                    int Ans = 0;
                    for(auto i : vecx){
                        for(auto j : vecy){
                            if(i == j) ++ Ans;
                            else if(i == pos){
                                if(r > 1) ++ Ans;
                            }else{
                                if(j == pos){
                                    if(r > 1) ++ Ans;
                                }else{
                                    if(r > 2) ++ Ans;
                                }
                            }
                        }
                    }
                    cout << Ans << '\n';
                }
            }
        }
        return;
    }
    if(c == 2){
        for(int i = 1; i < n; i ++){
            int u, v; cin >> u >> v;
            nbr[u].emplace_back(v), nbr[v].emplace_back(u);
        }
        dfs(1, 1);
        int m; cin >> m;
        while(m --){
            int s, t, x, y, r; cin >> s >> t >> x >> y >> r;
            if(x && y){
                cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << '\n';
            }else if(!x && !y){
                if(s == t) cout << 1 << '\n';
                else cout << 0 << '\n';
            }else{
                cout << 1 << '\n';
            }
        }
    }
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int T = 1;// cin >> T;
    while(T --) solve();
}