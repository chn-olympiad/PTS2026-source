#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int C;
void init(int c, int t) {
    C = c;
    return;
}
namespace sub1{
    const int MAXN = 20, MAXM = 160, MAXOP = 1e5 + 5, MAXS = 1 << 18;
    bitset<MAXM> b[MAXM], from[MAXM];
    bitset<MAXM> nb, nfrom;
    int op[MAXM];
    int id[MAXN][MAXN];
    int f[MAXM][MAXS], fr[MAXM][MAXS], flag[MAXM], t[MAXM];
    void solve(int n, int m, int k, int p, vector<int> u, vector<int> v){
        int e = n * (n - 1) / 2;
        for (int i = 1, cnt = 0; i <= n; i++){
            for (int j = i + 1; j <= n; j++){
                id[i][j] = ++cnt;
            }
        }
        for (int i = 1; i <= e; i++){
            b[i].reset();
            from[i].reset();
        }
        for (int s = 0; s < (1 << n); s++){
            if (__builtin_popcount(s) != k){
                continue;
            }
            nb.reset();
            nfrom.reset();
            for (int i = 1; i <= n; i++){
                for (int j = i + 1; j <= n; j++){
                    if (((s >> (i - 1)) & 1) && ((s >> (j - 1)) & 1)){
                        nb[id[i][j]] = 1;
                    }
                }
            }
            for (int i = 1; i <= e; i++){
                if (nb[i]){
                    if (b[i][i]){
                        nb ^= b[i];
                        nfrom ^= from[i];
                    }else{
                        b[i] = nb;
                        op[i] = s;
                        nfrom[i] = 1;
                        from[i] = nfrom; 
                        break;
                    }
                }
            }
        }

        for (int i = 1; i <= e; i++){
            if (b[i][i]){
                for (int j = 1; j <= e; j++){
                    if (i != j && b[j][i]){
                        b[j] ^= b[i];
                        from[j] ^= from[i];
                    }
                }
            }
        }
        memset(flag, 0, sizeof(flag));
        int tot = 0;
        for (int i = 1; i <= e; i++){
            if (!b[i][i]){
                flag[i] = ++tot;
            }
        }
        for (int i = 1; i <= e; i++){
            if (flag[i]){
                continue;
            }
            t[i] = 0;
            for (int j = 1; j <= e; j++){
                if (b[i][j] && flag[j]){
                    t[i] |= 1 << (flag[j] - 1);    
                }
            }
        }

        nb.reset();
        for (int i = 0; i < m; i++){
            if (u[i] > v[i]){
                swap(u[i], v[i]);
            }
            nb[id[u[i]][v[i]]] = 1;
        }
        int s = 0;
        for (int i = 1; i <= e; i++){
            if (nb[i] && flag[i]){
                s |= 1 << (flag[i] - 1);
            }
        }
        memset(f, -0x3f, sizeof(f));
        f[0][s] = 0;

        for (int i = 1; i <= e; i++){
            if (flag[i]){
                for (int s = 0; s < (1 << tot); s++){
                    f[i][s] = f[i - 1][s];
                }
                continue;
            }
            for (int s = 0; s < (1 << tot); s++){
                if (f[i][s ^ t[i]] < f[i - 1][s] + (!nb[i])){
                    f[i][s ^ t[i]] = f[i - 1][s] + (!nb[i]);
                    fr[i][s ^ t[i]] = 1;
                }
                if (f[i][s] < f[i - 1][s] + nb[i]){
                    f[i][s] = f[i - 1][s] + nb[i];
                    fr[i][s] = 0;
                }
            }
        }

        int ans = -1, stat = 0;
        for (int s = 0; s < (1 << tot); s++){
            if (f[e][s] + __builtin_popcount(s) > ans){
                ans = f[e][s] + __builtin_popcount(s);
                stat = s;
            }
        }
        report(ans);
        nfrom.reset();
        for (int i = e; i >= 1; i--){
            if (flag[i]){
                continue;
            }
            if (fr[i][stat]){
                nfrom ^= from[i];
                stat ^= t[i];
            }
        }
        for (int i = 1; i <= e; i++){
            if (!nfrom[i]){
                continue;
            }
            int s = op[i];
            vector<int> tmp;
            for (int i = 1; i <= n; i++){
                if ((s >> (i - 1)) & 1){
                    tmp.push_back(i);
                }
            }
            invert(tmp);
        }
    }
};
namespace sub2{
    const int MAXN = 505;
    bool edge[MAXN][MAXN];
    int deg[MAXN];
    void add(int u, int v){
        deg[u]++, deg[v]++;
        edge[u][v] = edge[v][u] = true;
    }
    void del(int u, int v){
        deg[u]--, deg[v]--;
        edge[u][v] = edge[v][u] = false;
    }
    void change(int u, int v){
        if (edge[u][v]){
            del(u, v);
        }else{
            add(u, v);
        }
    }
    void solve(int n, int m, int k, int p, vector<int> u, vector<int> v){
        memset(edge, 0, sizeof(edge));
        memset(deg, 0, sizeof(deg));
        for (int i = 1; i <= n; i++){
            for (int j = i + 1; j <= n; j++){
                add(i, j);
            }
        }
        for (int i = 0; i < m; i++){
            del(u[i], v[i]);
        }
        vector<vector<int>> res;
        for (int i = 1; i <= n; i++){
            while (deg[i] > 1){
                int u1 = 0, u2 = 0;
                for (int j = 1; j <= n; j++){
                    if (edge[i][j]){
                        if (!u1){
                            u1 = j;
                        }else{
                            u2 = j;
                            break;
                        }
                    }
                }
                change(i, u1);
                change(i, u2);
                change(u1, u2);
                vector<int> tmp;
                tmp.push_back(i);
                tmp.push_back(u1);
                tmp.push_back(u2);
                res.push_back(tmp);
            }
        }
        int cnt = 0;
        for (int i = 1; i <= n; i++){
            cnt += deg[i];
        }
        cnt /= 2;
        report(n * (n - 1) / 2 - cnt);
        for (auto x: res){
            invert(x);
        }
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if (C <= 4){
        sub1::solve(n, m, k, p, u, v);
    }else if (C >= 5 && C <= 7){
        sub2::solve(n, m, k, p, u, v);
    }else{
        report(n * (n - 1) / 2);
    }
}
