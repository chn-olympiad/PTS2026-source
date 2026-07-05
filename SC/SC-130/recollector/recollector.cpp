#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
template<typename _Tp>
void read(_Tp &x){
    x = 0;
    char c = getchar();
    while(!('0' <= c && c <= '9')) c = getchar();
    while('0' <= c && c <= '9') x = (x << 1) + (x << 3) + c - '0', c = getchar();
}
const int N = 5009, Q = 998244353;
vector<int> G[N], son[N];
int g[N][N], h[N][N], f[N][N], P[N], Inv[N], g1[N][N], del[N][N];
int fa[N], nxt[N], bson[N], sz[N], pre[N];
bool vis_g[N][N], vis_h[N][N], vis_f[N][N], vis_P[N], vis_g1[N][N];
ll qpow(ll a,ll b){
    ll ans = 1;
    while(b){
        if(b & 1) ans = ans * a % Q;
        a = a * a % Q;
        b >>= 1;
    }
    return ans;
}
void dfs(int u, int fath){
    // printf("u = %d fath = %d\n", u, fath);
    bool flag = false;
    sz[u] = 1;
    int las = 0;
    for(int v : G[u]) if(v != fath){
        if(!flag){
            bson[u] = v;
            flag = 1;
        }
        if(las) nxt[las] = v, pre[v] = las;
        las = v;
        son[u].push_back(v);
        dfs(v, u);
        fa[v] = u;
        sz[u] += sz[v];
    }
}
ll dp_h(int i, int j);
ll dp_g(int i, int j){
    if(!i) return (j == 0);
    if(!j) return 0;
    if(vis_g[i][j]) return g[i][j];
    vis_g[i][j] = 1;
    g[i][j] = 0;
    for(int k = 1; k <= min(j, sz[i]); k++){
        (g[i][j] += dp_g(nxt[i], j - k) * dp_h(i, k) % Q) %= Q;
    }
    return g[i][j];
}
ll dp_g1(int i, int j){
    if(!i) return (j == 0);
    if(!j) return 0;
    if(vis_g1[i][j]) return g1[i][j];
    vis_g1[i][j] = 1;
    g1[i][j] = 0;
    for(int k = 1; k <= min(j, sz[i]); k++){
        (g1[i][j] += dp_g1(pre[i], j - k) * dp_h(i, k) % Q) %= Q;
    }
    return g1[i][j];
}
ll dp_h(int i, int j){
    if(!bson[i]){
        return (j == 1);
    }
    if(!j) return 0;
    if(vis_h[i][j]) return h[i][j];
    vis_h[i][j] = 1;
    h[i][j] = 0;
    ll s1 = 0;
    for(int k = j - 1; k <= sz[i]; k++){
        (s1 += Inv[k] * dp_g(bson[i], k) % Q) %= Q;
    }
    for(int u : son[i]){
        ll sum = dp_h(u, j - 1) * (j - 1) % Q;
        (h[i][j] += sum * s1 % Q) %= Q;
    }
    return h[i][j];
}
ll dp_P(int i){
    if(i == 1) return 0;
    if(vis_P[i]) return P[i];
    vis_P[i] = 1;
    P[i] = 0;
    for(int k = 1; k <= sz[fa[i]]; k++){
        for(int c = 1; c <= k; c++){
            // if(i == 2) printf("add i = %d k = %d c = %d  %lld !!!\n", i, k, c, del[k - c][i] * dp_h(i, c) % Q * c % Q * Inv[k] % Q);
            (P[i] += del[k - c][i] * dp_h(i, c) % Q * c % Q * Inv[k] % Q) %= Q;
        }
    }
    return P[i];
}
ll dp_f(int i, int j){
    if(i == 1){
        return (j == 0);
    }
    if(vis_f[i][j]) return f[i][j];
    vis_f[i][j] = 1;
    f[i][j] = dp_f(fa[i], j) * dp_P(i) % Q;
    if(j) f[i][j] = ((f[i][j] + dp_f(fa[i], j - 1) * (1 - dp_P(i)) % Q) % Q + Q) % Q;
    return f[i][j];
}
int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, t;
    read(c), read(t);
    while(t--){
        int n;
        read(n);
        bool FA = true;
        for(int i = 1; i <= n; i++) G[i].clear(), son[i].clear();
        for(int i = 1; i < n; i++){
            int u, v;
            read(u), read(v);
            G[u].push_back(v);
            G[v].push_back(u);
            if(!(u == i && v == i + 1)) FA = false;
        }
        for(int i = 1; i <= n; i++) nxt[i] = pre[i] = bson[i] = fa[i] = sz[i] = 0;
        // printf("FA = %d\n", FA);
        dfs(1, 0);
        // for(int i = 1; i <= n; i++){
        //     printf("i = %d fai = %d szi = %d nxti = %d bsoni = %d\n", i, fa[i], sz[i], nxt[i], bson[i]);
        // }
        Inv[1] = 1;
        for(int i = 2; i <= n; i++) Inv[i] = qpow(i, Q - 2);
        // printf("P = %lld\n", (Inv[4] + 3 * Inv[2] % Q * Inv[5] % Q) % Q);
        if(FA) printf("0\n");
        else{
            for(int i = 0; i <= n; i++){
                for(int j = 0; j <= n; j++){
                    vis_f[i][j] = vis_g[i][j] = vis_h[i][j] = vis_P[i] = vis_g1[i][j] = 0;
                    f[i][j] = g[i][j] = h[i][j] = P[i] = vis_g1[i][j] = 0;
                }
            } 
            for(int num = 0; num <= n; num++){
                for(int u = 1; u <= n; u++){
                    del[num][u] = 0;
                    for(int i = 0; i <= num; i++) (del[num][u] += dp_g1(pre[u], i) * dp_g(nxt[u], num - i) % Q) %= Q;
                }
            }
            // printf("ggg = %lld hhh = %lld\n", dp_g(7, 1), dp_h(7, 1));
            // for(int i = 2; i <= n; i++) printf("P[%d] = %lld\n", i, dp_P(i));
            // printf("Inv3 = %lld\n", Inv[3]);
            // printf("hhhhh = %lld\n", dp_h(1, 3));
            ll ans = 0;
            for(int i = 1; i <= n; i++){
                ll sum = 0;
                for(int j = 0; j <= n; j++){
                    (sum += dp_f(i, j)) %= Q;
                    (ans += dp_f(i, j) * j % Q) %= Q;
                }
                // printf("Psum = %lld\n", sum);
            }
            printf("%lld\n", ans);
        }
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}