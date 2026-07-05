#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define il inline
il int rd(){
    int s = 0, w = 1;
    char ch = getchar();
    for (; ch < '0' || ch > '9'; ch = getchar()) if (ch == '-') w = -1;
    for (; ch >= '0' && ch <= '9'; ch = getchar()) s = ((s << 1) + (s << 3) + ch - 48);
    return s * w;
}
const int N = 5005, P = 998244353;
il int ksm(int x, int r){
    int ans = 1;
    for (; r; x = 1ll * x * x % P, r >>= 1) if (r & 1) ans = 1ll * ans * x % P;
    return ans;
}
int cid, T, n, f[N][N], g[N], sz[N], dp1[N][N], dp2[N][N], sm1[N], sm2[N], tmp[N], inv[N];
vector <int> e[N], son;
void dfs(int u, int fa){
    sz[u] = 1, g[u] = 0;
    for (int v : e[u]) if (v != fa) dfs(v, u), sz[u] += sz[v], g[u] = (g[u] + g[v]) % P;
    for (int i = 1; i <= sz[u]; i++) f[u][i] = 0;
    if (sz[u] == 1) return f[u][1] = 1, void();
    son.clear();
    for (int v : e[u]) if (v != fa) son.push_back(v);
    if (son.size() == 1){
        int v = son.back();
        for (int i = 1; i <= sz[v]; i++) f[u][i + 1] = f[v][i];
        return ;
    }
    for (int c = 0; c < son.size(); c++){
        int v = son[c]; sm1[c] = c ? sm1[c - 1] : 1;
        if (sm1[c] == 1){
            for (int i = 1; i <= sz[v]; i++) dp1[c][i] = f[v][i]; dp1[c][sz[v] + 1] = 0;
            sm1[c] += sz[v]; continue;
        }
        for (int i = 1; i <= sm1[c] + sz[v]; i++) dp1[c][i] = 0;
        for (int i = 1; i <= sz[v]; i++) for (int j = 1; j <= sm1[c]; j++)
            dp1[c][i + j] = (dp1[c][i + j] + 1ll * dp1[c - 1][j] * f[v][i] % P) % P;
        sm1[c] += sz[v];
    }
    sm2[son.size()] = 1;
    for (int c = son.size() - 1; ~c; c--){
        int v = son[c]; sm2[c] = sm2[c + 1];
        if (sm2[c] == 1){
            for (int i = 1; i <= sz[v]; i++) dp2[c][i] = f[v][i]; dp2[c][sz[v] + 1] = 0;
            sm2[c] += sz[v]; continue;
        }
        for (int i = 1; i <= sm2[c] + sz[v]; i++) dp2[c][i] = 0;
        for (int i = 1; i <= sz[v]; i++) for (int j = 1; j <= sm2[c]; j++)
            dp2[c][i + j] = (dp2[c][i + j] + 1ll * dp2[c + 1][j] * f[v][i] % P) % P;
        sm2[c] += sz[v];
    }
    // if (u == 2) cout << dp2[1][1] << " Lre\n";
    for (int c = 0; c < son.size(); c++){
        int v = son[c];
        if (c == 0){
            for (int i = 1; i <= sz[u] - sz[v]; i++) tmp[i] = dp2[c + 1][i];
        } else if (c == son.size() - 1){
            for (int i = 1; i <= sz[u] - sz[v]; i++) tmp[i] = dp1[c - 1][i];
        } else{
            for (int i = 0; i <= sz[u] - sz[v]; i++) tmp[i] = 0;
            for (int i = c; i <= sm1[c - 1]; i++) for (int j = son.size() - c - 1; j <= sm2[c + 1]; j++)
                tmp[i + j] = (tmp[i + j] + 1ll * dp1[c - 1][i] * dp2[c + 1][j] % P) % P;
        }
        for (int s = 1; s <= sz[u] - sz[v]; s++){
            // if (u == 2) cout << v << " " << s << ":" << tmp[s] << "\n";
            for (int i = 1; i <= sz[v]; i++){
                int Tmp = 1ll * i * inv[i + s] % P * f[v][i] % P * tmp[s] % P;
                f[u][i + 1] = (f[u][i + 1] + Tmp) % P;
                g[u] = (g[u] + 1ll * Tmp * (sz[u] - sz[v] - 1) % P) % P;
            }
        }

    }
    // printf ("%d %d : ", u, g[u]);
    // for (int i = 1; i <= sz[u]; i++) printf ("%d ", f[u][i]); puts("");
}
signed Main(){
    n = rd();
    for (int i = 1; i <= n; i++) e[i].clear();
    for (int i = 1, u, v; i < n; i++) u = rd(), v = rd(), e[u].push_back(v), e[v].push_back(u);
    dfs(1, 0), printf ("%d\n", g[1]);
    return 0;
}
signed main(){
    freopen ("recollector.in", "r", stdin);
    freopen ("recollector.out", "w", stdout);
    inv[1] = 1;
    for (int i = 2; i <= 5000; i++) inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    for (cid = rd(), T = rd(); T--;) Main();
    return 0;
}
/*
g++ recollector.cpp -o recollector -O2 -std=c++14
*/