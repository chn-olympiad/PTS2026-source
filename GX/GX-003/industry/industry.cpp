#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
using namespace std;
typedef long long LL;

const int MAX_N = 1e5+10;

int Case, n, q, degs[MAX_N];
vector<int> e[MAX_N];

int dfn[MAX_N], dep[MAX_N], siz[MAX_N], fa[MAX_N], hson[MAX_N], htop[MAX_N], dfn_id;

void dfs_fir (int u, int f) {
    dep[u] = dep[f] + 1;
    fa[u] = f;
    siz[u] = 1;
    hson[u] = 0;
    for(auto v : e[u]) {
        if(v == f) continue;
        dfs_fir(v, u);
        siz[u] += siz[v];
        if(siz[v] > siz[hson[u]]) hson[u] = v;
    }
}

void dfs_sec (int u, int t) {
    htop[u] = t;
    dfn[u] = ++ dfn_id;
    if(hson[u] > 0) {
        dfs_sec(hson[u], t);
        for(auto v : e[u]) {
            if(v == fa[u] || v == hson[u]) continue;
            dfs_sec(v, v);
        }
    }
}

int lca (int x, int y) {
    while(htop[x] != htop[y]) {
        if(dep[htop[x]] < dep[htop[y]]) swap(x, y);
        x = fa[htop[x]];
    }
    if(dep[x] > dep[y]) swap(x, y);
    return x;
}

namespace try_1_Case_1 {

    int centres;

    bool pan_duan (int x, int y, int r) {
        if(x == y) return true;
        if(x == centres) {
            if(r >= 2) return true;
            else return false;
        }
        else {
            if(y == centres && r >= 2) return true;
            else if(r >= 3) return true;
            else return false;
        }
    }

    void run () {
        for(int i = 1; i <= n; i ++) {
            if(degs[i] > 1) {
                centres = i;
                break;
            }
        }
        int gx[4], fx = 0, gy[4], fy = 0;
        for(int ques = 1, s, t, ox, oy, r; ques <= q; ques ++) {
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            fx = 0;
            fy = 0;
            if(ox == 0 || s == t) {
                fx = 1;
                gx[1] = s;
            }
            else {
                gx[++ fx] = s;
                gx[++ fx] = t;
                if(s != centres && t != centres) gx[++ fx] = centres;
            }
            if(oy == 0 || s == t) {
                fy = 1;
                gy[1] = t;
            }
            else {
                gy[++ fy] = s;
                gy[++ fy] = t;
                if(s != centres && t != centres) gy[++ fy] = centres;
            }
            int ans = 0;
            for(int i = 1; i <= fx; i ++) {
                for(int j = 1; j <= fy; j ++) {
                    if(pan_duan(gx[i], gy[j], r)) ++ ans;
                }
            }
            printf("%d\n",ans);
        }
    }
}

namespace try_2_Case_2 {
    void run () {
        for(int ques = 1, s, t, ox, oy, r; ques <= q; ques ++) {
            scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
            if(ox == 1 && oy == 1) {
                int lc = lca(s, t);
                printf("%d\n",dep[s]+dep[t]-dep[lc]-dep[fa[lc]]);
            }
            else if(ox == 0 && oy == 0) {
                if(s != t) printf("0\n");
                else printf("1\n");
            }
            else {
                printf("1\n");
            }
        }
    }
}

namespace try_3 {
    void run () {

    }
}

int main () {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&Case,&n);
    for(int i = 1, u, v; i <= n-1; i ++) {
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
        ++ degs[u];
        ++ degs[v];
    }
    dfs_fir(1, 0);
    dfs_sec(1, 1);
    scanf("%d",&q);
    if(Case == 1) {
        try_1_Case_1::run();
        return 0;
    }
    if(Case == 2) {
        try_2_Case_2::run();
        return 0;
    }
    return 0;
}
