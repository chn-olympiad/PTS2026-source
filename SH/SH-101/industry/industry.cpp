#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
const int N = 1e5 + 5, M = 20;
int c, n, m, cnt, head[N], deg[N], dep[N], siz[N], maxdep[N], smaxdep[N], exdep[N], outdep[N], f[N][M];
struct node{
    int v, nxt;
}e[N << 1];
void add(int u, int v){
    e[++cnt] = (node){v, head[u]};
    head[u] = cnt, deg[u]++;
}
void dfs(int u, int fa){
    f[u][0] = fa, dep[u] = dep[fa] + 1;
    siz[u] = 1, maxdep[u] = dep[u], smaxdep[u] = 0;
    for (int i = 1; i <= 19; i++){
        f[u][i] = f[f[u][i - 1]][i - 1];
    }
    int child = 0;
    for (int i = head[u]; i; i = e[i].nxt){
        int v = e[i].v;
        if (v == fa){
            continue;
        }
        child++;
        dfs(v, u);
        siz[u] += siz[v];
        if (smaxdep[v] >= maxdep[u]){
            maxdep[u] = maxdep[v], smaxdep[u] = smaxdep[v];
        }
        else if (maxdep[v] >= maxdep[u]){
            smaxdep[u] = maxdep[u], maxdep[u] = maxdep[v];
        }
        else if (maxdep[v] >= smaxdep[u]){
            smaxdep[u] = maxdep[v];
        }
    }
    for (int i = head[u]; i; i = e[i].nxt){
        int v = e[i].v;
        if (v == fa){
            continue;
        }
        if (child != 1){
            if (maxdep[v] == maxdep[u]){
                exdep[v] = smaxdep[u];
            }
            else{
                exdep[v] = maxdep[u];
            }
        }
        outdep[v] = max(exdep[v], outdep[u]);
    }
}
namespace A{
    int rt;
    int calc(int x, int y, int r){
        if (x == y){
            return (r >= 1);
        }
        if (x == rt || y == rt){
            return (r >= 2);
        }
        return (r >= 3);
    }
    void solve(){
        for (int i = 1; i <= n; i++){
            if (deg[i] == n - 1){
                rt = i;
                break;
            }
        }
        scanf("%d", &m);
        while (m--){
            int s, t, ox, oy, r, ans = 0;
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            if (ox == 0 && oy == 0){
                ans = calc(s, t, r);
            }
            else if (ox == 0 && oy == 1){
                if (s == t){
                    ans = calc(s, t, r);
                }
                else if (s == rt || t == rt){
                    ans = calc(s, s, r) + calc(s, t, r);
                }
                else{
                    ans = calc(s, s, r) + calc(s, rt, r) + calc(s, t, r);
                }
            }
            else if (ox == 1 && oy == 0){
                if (s == t){
                    ans = calc(s, t, r);
                }
                else if (s == rt || t == rt){
                    ans = calc(t, t, r) + calc(s, t, r);
                }
                else{
                    ans = calc(t, t, r) + calc(rt, t, r) + calc(s, t, r);
                }
            }
            else{
                if (s == t){
                    ans = calc(s, t, r);
                }
                else if (s == rt || t == rt){
                    ans = calc(s, s, r) + calc(s, t, r) + calc(t, s, r) + calc(t, t, r);
                }
                else{
                    ans = calc(s, s, r) + calc(s, rt, r) + calc(s, t, r) + calc(rt, s, r) + calc(rt, rt, r) + calc(rt, t, r) + calc(t, s, r) + calc(t, rt, r) + calc(t, t, r);
                }
            }
            printf("%d\n", ans);
        }
    }
}
namespace B{
    int lca(int u, int v){
        if (dep[u] < dep[v]){
            swap(u, v);
        }
        for (int i = 19; i >= 0; i--){
            if (dep[f[u][i]] >= dep[v]){
                u = f[u][i];
            }
        }
        if (u == v){
            return u;
        }
        for (int i = 19; i >= 0; i--){
            if (f[u][i] != f[v][i]){
                u = f[u][i], v = f[v][i];
            }
        }
        return f[u][0];
    }
    int dis(int u, int v){
        int l = lca(u, v);
        return dep[u] + dep[v] - dep[l] - dep[f[l][0]];
    }
    void solve(){
        scanf("%d", &m);
        while (m--){
            int s, t, ox, oy, r;
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            if (ox == 0 && oy == 0){
                printf("%d\n", (s == t));
            }
            else if (ox == 0 && oy == 1){
                printf("1\n");
            }
            else if (ox == 1 && oy == 0){
                printf("1\n");
            }
            else{
                printf("%d\n", dis(s, t));
            }
        }
    }
}
namespace C{
    void solve(){
        scanf("%d", &m);
        while (m--){
            int s, t, ox, oy, r;
            scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            if (f[t][0] == s){
                printf("%d\n", (maxdep[t] >= exdep[t]));
            }
            else if (f[s][0] == t){
                int maxn = max(exdep[s], outdep[t]);
                printf("%d\n", (maxdep[s] >= maxn));
            }
            else{
                printf("0\n");
            }
        }
    }
}
int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    scanf("%d%d", &c, &n);
    for (int i = 1; i < n; i++){
        int u, v;
        scanf("%d%d", &u, &v);
        add(u, v), add(v, u);
    }
    dfs(1, 0);
    // for (int i = 1; i <= n; i++){
    //     printf("%d, %d, %d, %d\n", maxdep[i], smaxdep[i], exdep[i], outdep[i]);
    // }
    if (c == 1){
        A::solve();
    }
    else if (c == 2){
        B::solve();
    }
    else if (c == 3 || c == 4){
        C::solve();
    }
}