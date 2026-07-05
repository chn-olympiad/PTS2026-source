#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 10;
int c, n;
vector<int> g[N];
int m;

namespace solve1{
    int rt;
    int calc(int x, int y){
        if(x == rt){
            return y == rt ? 1 : 2;
        } else {
            return x == y ? 1 : (y == rt ? 2 : 3);
        }
    }
    int main(){
        rt = 1;
        for(int i = 1; i <= n; ++ i){
            if(g[i].size() >= 2){
                rt = i;
            }
        }
        while(m --){
            int s, t, ox, oy, r;
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            vector<int> X, Y;
            if(ox == 0 || s == t){
                X.push_back(s);
            } else if(s != rt && t != rt){
                X.push_back(s);
                X.push_back(rt);
                X.push_back(t);
            } else {
                X.push_back(s);
                X.push_back(t);
            }
            if(oy == 0 || s == t){
                Y.push_back(t);
            } else if(s != rt && t != rt){
                Y.push_back(s);
                Y.push_back(rt);
                Y.push_back(t);
            } else {
                Y.push_back(s);
                Y.push_back(t);
            }
            int ans = 0;
            for(int i : X){
                for(int j : Y){
                    // printf("[%d %d]", i, j);
                    if(calc(i, j) <= r){
                        ++ ans;
                    }
                }
            }
            printf("%d\n", ans);
        }
        return 0;
    }
}
namespace solve2{
    int anc[20][N], dep[N];
    void dfs(int x, int fa){
        anc[0][x] = fa;
        dep[x] = dep[fa] + 1;
        for(int i = 1; i < 20; ++ i) anc[i][x] = anc[i-1][anc[i-1][x]];
        for(int i : g[x]) if(i != fa) dfs(i, x);
    }
    int lca(int x, int y){
        if(dep[x] < dep[y]) swap(x, y);
        for(int i = 19; i >= 0; -- i) if(dep[anc[i][x]] >= dep[y]) x = anc[i][x];
        if(x == y) return x;
        for(int i = 19; i >= 0; -- i) if(anc[i][x] != anc[i][y]) x = anc[i][x], y = anc[i][y];
        return anc[0][x];
    }
    int calc(int x, int y){
        if(y == 0) return 0;
        return dep[lca(x, y)];
    }
    int calc(int x, int s, int t, int l){
        if(x == 0) return 0;
        return calc(x, s) + calc(x, t) - calc(x, l) - calc(x, anc[0][l]);
    }
    int main(){
        dfs(1, 0);
        while(m --){
            int s, t, S, T, ox, oy, r;
            scanf("%d%d%d%d%d", &s, &T, &ox, &oy, &r);
            if(ox == 0){
                t = s;
            } else {
                t = T;
            }
            if(oy == 0){
                S = T;
            } else {
                S = s;
            }
            int L = lca(s, t), R = lca(S, T);
            printf("%d\n", calc(s, S, T, R) + calc(t, S, T, R) - calc(L, S, T, R) - calc(anc[0][L], S, T, R));
        }
        return 0;
    }
}
namespace solve5678{
    vector<int> G[N];
    unsigned long long hsh[N];
    int siz[N];
    int pr[N], vis[N], prc;
    bool cmp(int x, int y){
        for(int i = 0; i < min(G[x].size(), G[y].size()); ++ i){
            if(hsh[G[x][i]] != hsh[G[y][i]]){
                return cmp(G[x][i], G[y][i]);
            }
        }
        if(G[x].size() <= G[y].size()) return 0;
        return 1;
    }
    void dfs(int x, int fa){
        siz[x] = 1;
        hsh[x] = 1;
        vector<int> ().swap(G[x]);
        for(int i : g[x]){
            if(i == fa) continue;
            G[x].push_back(i);
            dfs(i, x);
            hsh[x] += hsh[i] * pr[siz[i]]; 
            siz[x] += siz[i];
        }
        sort(G[x].begin(), G[x].end(), cmp);
    }
    int main(){
        for(int i = 2; i <= 100000; ++ i){
            if(!vis[i]){
                pr[++prc] = i;
            }
            for(int j = 1; j <= prc && i * pr[j] <= 100000; ++ j){
                vis[i*pr[j]] = 1;
            }
        }
        while(m --){
            int s, t, ox, oy, r;
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            // cerr << "---------------\n";
            dfs(s, 0);
            int sm = 1;
            for(int i = 1; i <= n; ++ i){
                if(cmp(i, t)){
                    ++ sm;
                }
            }
            printf("%d\n", sm <= r ? 1 : 0);
        }
        return 0;
    }
}
namespace solve34{
    int pr[3000010], vis[3000010], prc;
    int dep[N], anc[N];
    void dfs(int x, int fa){
        dep[x] = dep[fa] + 1;
        anc[x] = fa;
        for(int i : g[x]){
            if(i != fa){
                dfs(i, x);
            }
        }
    }
    vector<int> G[N];
    unsigned long long hsh[N];
    int siz[N];
    bool cmp(int x, int y){
        for(int i = 0; i < min(G[x].size(), G[y].size()); ++ i){
            if(hsh[G[x][i]] != hsh[G[y][i]]){
                return cmp(G[x][i], G[y][i]);
            }
        }
        if(G[x].size() <= G[y].size()) return 0;
        return 1;
    }
    void calc(int x, int fa){
        siz[x] = 1;
        hsh[x] = 1;
        vector<int> ().swap(G[x]);
        for(int i : g[x]){
            if(i == fa) continue;
            G[x].push_back(i);
            calc(i, x);
            hsh[x] += hsh[i] * pr[siz[i]]; 
            siz[x] += siz[i];
        }
        sort(G[x].begin(), G[x].end(), cmp);
    }
    int rt;
    int main(){
        for(int i = 2; i <= 3000000; ++ i){
            if(!vis[i]){
                pr[++prc] = i;
            }
            for(int j = 1; j <= prc && i * pr[j] <= 3000000; ++ j){
                vis[i*pr[j]] = 1;
            }
        }
        dfs(1, 0);
        int mxd = 0, pos = 0;
        for(int i = 1; i <= n; ++ i){
            if(dep[i] > mxd){
                mxd = dep[i];
                pos = i;
            }
        }
        dfs(pos, 0);
        mxd = 0, pos = 0;
        for(int i = 1; i <= n; ++ i){
            if(dep[i] > mxd){
                mxd = dep[i];
                pos = i;
            }
        }
        for(int i = 1; i <= mxd / 2; ++ i){
            pos = anc[pos];
        }
        rt = pos;
        dfs(rt, 0);
        calc(rt, 0);
        int rtans = G[rt][0];
        while(m --){
            int s, t, ox, oy, r;
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            if(s == t){
                printf("1\n");
            } else if(s != rt){
                printf("%d\n", t == anc[s] ? 1 : 0);
            } else {
                bool flg = 0;
                // cerr << t << ' ' << rtans << '\n';
                // cerr << hsh[t] << ' ' << hsh[rtans] << '\n';
                if(t == rtans) flg = 1;
                if(hsh[t] == hsh[rtans]) flg = 1;
                printf("%d\n", flg ? 1 : 0);
            }
        }
        return 0;
    }
}

int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    scanf("%d%d", &c, &n);
    for(int i = 1; i < n; ++ i){
        int u, v;
        scanf("%d%d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    scanf("%d", &m);
    if(c == 1){
        solve1::main();
    } else if(c == 2){
        solve2::main();
    } else if(c == 3 || c == 4){
        solve34::main();
    } else {
        solve5678::main();
    }
    return 0;
}