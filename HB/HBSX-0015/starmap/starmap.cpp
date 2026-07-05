#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long ll;
const int maxn = 5e2+5;

void init(int c, int t) {
    return;
}

bool e[maxn][maxn];
int deg[maxn];

vector<int> rng;
int rt = 0;

int n, m;


bool book[maxn];
bool vis[maxn];

bool dfs1(int u, int f){
    if(book[u]) return 0;
    vis[u] = 1;
    rng.push_back(u);
    for(int v = 1;v <= n;v++){
        if(v == f) continue;
        if(!e[u][v]) continue;
        if(book[v]) continue;
        if(vis[v]){
           rt = v; return 1;
        }
        if(dfs1(v, u)) return 1;
    }
    rng.pop_back();
    return 0;
}

vector<vector<int> > ans;

bool check(){
    for(int i = 1;i <= n;i++) vis[i] = book[i];
    rt = 0; rng.clear();
    for(int i = 1;i <= n;i++){
        if(dfs1(i, 0)){
            bool flag = 0;
            for(int j = 0;j + 1 < rng.size();j++){
                int u = rng[j];
                if(!flag){
                    if(u == rt) flag = 1;
                    continue;
                }
                int v = rng[j + 1];
                ans.push_back({rt, u, v});
                e[rt][u] ^= 1; e[u][rt] ^= 1;
                e[u][v] ^= 1; e[v][u] ^= 1;
                e[v][rt] ^= 1; e[rt][v] ^= 1;
            }
            return 1;
        }
        else{
            for(int j = 1;j <= n;j++) book[i] = vis[i];
        }
    }
    return 0;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    ::n = n; ::m = m;
    if(k == 2){
        for(int i = 0;i < m;i++){
            e[u[i]][v[i]] = 1;
        }
        report(n * (n - 1) / 2);
        for(int i = 1;i <= n;i++){
            for(int j = i + 1;j <= n;j++){
                if(!e[i][j]) invert({i, j});
            }
        }
    }
    else if(k == 3){
        int x = 0;
        for(int i = 1;i <= n;i++){
            for(int j = 1;j <= n;j++){
                if(i != j) e[i][j] = 1;
            }
            deg[i] = n - 1;
        }
        for(int i = 0;i < m;i++){
            deg[u[i]] --, deg[v[i]] --;
            e[u[i]][v[i]] = e[v[i]][u[i]] = 0;
        }
        for(int i = 1;i <= n;i++){
            if(deg[i] & 1) x ++;
        }
        report(n * (n - 1) / 2 - x / 2);
        for(int i = 1;i <= n;i++) book[i] = vis[i] = 0;
        while(check());
        for(int i = 1;i <= n;i++){
            deg[i] = 0;
            for(int j = 1;j <= n;j++){
                if(e[i][j]) deg[i] ++;
            }
        }
        for(int i = 1;i <= n;i++){
            if(!(deg[i] & 1)) continue;
            int u = 1;
            for(u = 1;u <= n;u++) if(e[i][u]) break;
            while(deg[u] > 1){
                for(int j = 1;j <= n;j++){
                    if(j == i) continue;
                    if(e[u][j]){
                        ans.push_back({i, u, j});
                        e[u][j] ^= 1, e[j][u] ^= 1;
                        e[i][u] ^= 1, e[u][i] ^= 1;
                        e[i][j] ^= 1, e[j][i] ^= 1;
                        deg[u] -= 2;
                        u = j;
                        break;
                    }
                }
            }
        }
        for(int i = (int)ans.size() - 1;i >= 0;i--){
            invert(ans[i]);
            // cout << ans[i][0] << ' ' << ans[i][1] << ' ' << ans[i][2] << endl;
        }
        ans.clear();
        for(int i = 1;i <= n;i++){
            for(int j = 1;j <= n;j++) e[i][j] = 0;
            deg[i] = 0; book[i] = vis[i] = 0;
        }
        ::n = ::m = rt = 0; rng.clear();
    }
}

