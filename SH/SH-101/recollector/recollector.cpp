#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
#define int long long
const int N = 5e3 + 5, mod = 998244353;
int c, t, n, cnt, head[N], siz[N], f[N][N], g[N], h[N], h2[N], inv[N];
int add(int a, int b){
    return (a + b >= mod ? a + b - mod : a + b);
}
int sub(int a, int b){
    return (a < b ? a - b + mod : a - b);
}
void chkadd(int &a, int b){
    a = add(a, b);
}
void chksub(int &a, int b){
    a = sub(a, b);
}
void init(){
    inv[1] = 1;
    for (int i = 2; i < N; i++){
        inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    }
}
struct node{
    int v, nxt;
}e[N << 1];
void addedge(int u, int v){
    e[++cnt] = (node){v, head[u]};
    head[u] = cnt;
}
void dfs(int u, int fa){
    siz[u] = 1;
    int child = 0;
    for (int i = head[u]; i; i = e[i].nxt){
        int v = e[i].v;
        if (v == fa){
            continue;
        }
        child++;
        dfs(v, u);
        siz[u] += siz[v];
    }
    if (!child){
        f[u][1] = 1;
        return;
    }
    for (int i = head[u]; i; i = e[i].nxt){
        int v = e[i].v;
        if (v == fa){
            continue;
        }
        for (int j = 1; j <= n; j++){
            h[j] = f[v][j] * j % mod;
        }
        for (int j = head[u]; j; j = e[j].nxt){
            int v2 = e[j].v;
            if (v2 == fa || v2 == v){
                continue;
            }
            for (int k = 1; k <= n; k++){
                h2[k] = h[k], h[k] = 0;
            }
            for (int k = 1; k <= n; k++){
                for (int l = 1; l <= k; l++){
                    chkadd(h[k], h2[l] * f[v2][k - l] % mod);
                }
            }
        }
        int sum = 0;
        for (int j = 1; j <= n; j++){
            chkadd(sum, h[j] * inv[j] % mod);
        }
        g[v] = sum;
        for (int j = 1; j <= n; j++){
            chkadd(f[u][j], g[v] * f[v][j - 1] % mod);
        }
    }
}
signed main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    init();
    scanf("%lld%lld", &c, &t);
    while (t--){
        cnt = 0;
        memset(head, 0, sizeof(head));
        memset(f, 0, sizeof(f));
        memset(g, 0, sizeof(g));
        memset(e, 0, sizeof(e));
        scanf("%lld", &n);
        bool f = true;
        for (int i = 1; i < n; i++){
            int u, v;
            scanf("%lld%lld", &u, &v);
            addedge(u, v), addedge(v, u);
            if (u != i || v != i + 1){
                f = false;
            }
        }
        if (f){
            printf("0\n");
            continue;
        }
        dfs(1, 0);
        int ans = 0;
        for (int i = 2; i <= n; i++){
            chkadd(ans, sub(1, g[i]) * siz[i] % mod);
        }
        printf("%lld\n", ans);
    }
}