#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10, logN = 23;
int d[N], f[logN][N], h[N], low[N];
vector<int> G[N], X, Y;
void dfs(int u, int fath){
    low[u] = h[u];
    for(int v : G[u]) if(v != fath){
        f[0][v] = u;
        h[v] = h[u] + 1;
        dfs(v, u);
        low[u] = max(low[v], low[u]);
    }
}
int lca(int x, int y){
    if(h[x] < h[y]) swap(x, y);
    for(int i = logN - 1; i >= 0; i--){
        if(h[f[i][x]] >= h[y]) x = f[i][x];
    }
    if(x == y) return x;
    for(int i = logN - 1; i >= 0; i--){
        if(f[i][x] != f[i][y]){
            x = f[i][x];
            y = f[i][y];
        }
    }
    return f[0][x];
}
int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c, n;
    scanf("%d%d", &c, &n);
    for(int i = 1; i < n; i++){
        int u, v;
        scanf("%d%d", &u, &v);
        d[u]++;
        d[v]++;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    bool FA = false;
    int root = 0;
    for(int i = 1; i <= n; i++){
        if(d[i] == n - 1) FA = true, root = i;
    }
    int m;
    scanf("%d", &m);
    h[1] = 1;
    dfs(1, 0);
    for(int i = 1; i < logN; i++){
        for(int j = 1; j <= n; j++){
            f[i][j] = f[i - 1][f[i - 1][j]];
        }
    }
    while(m--){
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        if(FA){
            X.clear(), Y.clear();
            if(!ox) X.push_back(s);
            else{
                if(d[s] == 1 && d[t] == 1){
                    X.push_back(s);
                    X.push_back(t);
                    X.push_back(root);
                }else if(s != t){
                    X.push_back(s);
                    X.push_back(t);
                }else X.push_back(s);
            }
            if(!oy) Y.push_back(t);
            else{
                if(d[s] == 1 && d[t] == 1){
                    Y.push_back(s);
                    Y.push_back(t);
                    Y.push_back(root);
                }else if(s != t){
                    Y.push_back(s);
                    Y.push_back(t);
                }else Y.push_back(s);
            }
            int ans = 0;
            for(int x : X){
                for(int y : Y){
                    int rk = 0;
                    if(x == root) rk = y == root ? 1 : 2;
                    else rk = x == y ? 1 : (y == root ? 2 : 3);
                    ans += rk <= r;
                }
            }
            printf("%d\n", ans);
        }else if(r == 1){
            if(ox && oy){
                int lc = lca(s, t);
                printf("%d\n", h[s] + h[t] - 2 * h[lc] + 1);
            }else if(ox | oy){
                printf("1\n");
            }else printf("0\n");
        }else if(r == 2){
            int lc = lca(s, t);
            int dis = h[s] + h[t] - 2 * h[lc] + 1;
            if(dis == 1) printf("1\n");
            else if(dis == 2){
                printf("1\n");
            }else printf("0\n");
        }
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}