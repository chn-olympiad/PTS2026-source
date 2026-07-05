#include<bits/stdc++.h>
using namespace std;

#define int long long
const int N = 5e3 + 5, mod = 998244353;
int typ, T, n, u, v, w[N], inv[N], smxd;
vector<int> to[N];

int dep[N], mxdep[N], f[N][N], Ans;
int son[N], sn;
int len[N], lson[N];
int F[N], G[N], H[N], _H[N];

inline int qstp(int a, int k) {int res = 1; for(; k; a = a * a % mod, k >>= 1) if(k & 1) res = res * a % mod; return res;}
inline void ADD(int &a, int b) {a += b, a >= mod && (a -= mod);}
inline bool mydiv(int fn, int hn){
    int gn = hn - fn, hp = -1, fp = -1;
    for(int i = 0; i <= gn; ++i) G[i] = 0;
    for(int i = hn; ~i; --i) if(H[i]) {hp = i; break;}
    for(int i = fn; ~i; --i) if(F[i]) {fp = i; break;}
    if(fp == -1) return false;
    if(hp == -1) return false;
    int now = hp - fp, now_h = hp, invp = qstp(F[fp], mod - 2);
    G[now] = H[hp] * invp % mod;
    for(int i = 0; i <= fp; ++i) ADD(H[i + now], mod - G[now] * F[i] % mod);
    while(1){
        int awa = -1;
        for(int i = now_h - 1; ~i; --i) if(H[i]) {awa = i; break;}
        if(awa == -1) break;
        if(awa < fp) break;
        now = awa - fp, now_h = awa;
        G[now] = H[awa] * qstp(F[fp], mod - 2) % mod;
        for(int i = 0; i <= fp; ++i) ADD(H[i + now], mod - G[now] * F[i] % mod);
    } 
    return true;
}  
inline void getl(int u, int from){
    lson[u] = 0, len[u] = 1;
    for(auto v : to[u])
        if(v ^ from){
            getl(v, u);
            if(lson[u] == 0 || len[v] > len[lson[u]]) lson[u] = v;
        }  
    if(lson[u]) len[u] = len[lson[u]] + 1; 
}
inline void dfs(int u, int from){
    if(!lson[u]) {f[u][1] = 1; return ;}
    for(auto v : to[u]) if(v ^ from) dfs(v, u);
    
    sn = 0;
    int sz_dep = 0;
    for(auto v : to[u]) if(v ^ from) son[++sn] = v, sz_dep += len[v];
    for(int i = 0; i <= len[u] + 1; ++i) f[u][i] = 0;
    for(int i = 0; i <= sz_dep; ++i) F[i] = H[i] = _H[i] = 0;
    F[0] = 1;
    for(int i = 1, v, sz_now = 0; i <= sn; ++i){
        v = son[i];
        if(v != lson[u]){
            for(int i = 0; i <= sz_now; ++i) G[i] = F[i], F[i] = 0;
            for(int i = 0; i <= sz_now; ++i)
                for(int j = 1; j <= len[v]; ++j)
                    ADD(F[i + j], G[i] * f[v][j] % mod);
            sz_now += len[v];
        }  
    }
    for(int i = 1; i <= len[lson[u]]; ++i)
        for(int j = 0; j <= sz_dep - len[lson[u]]; ++j){
            int res = f[lson[u]][i] * F[j] % mod * inv[i + j] % mod * i % mod;
            ADD(w[lson[u]], res);
            ADD(f[u][i + 1], res);
            ADD(_H[i + j], f[lson[u]][i] * F[j] % mod);
        }
    for(int i = 1, v; i <= sn; ++i){
        v = son[i];
        if(v != lson[u]){
            for(int j = 0; j <= len[v]; ++j) F[j] = f[v][j];
            for(int j = 0; j <= sz_dep; ++j) H[j] = _H[j];
            if(!mydiv(len[v], sz_dep)) continue;
            for(int j = 1; j <= len[v]; ++j){
                for(int k = 0; k <= sz_dep - len[v]; ++k){
                    int res = f[v][j] * G[k] % mod * inv[j + k] % mod * j % mod;
                    ADD(w[v], res);
                    ADD(f[u][j + 1], res);
                }
            }
        }
    }
}
inline void getans(int u, int from){
    ADD(Ans, w[u]);
    for(auto v : to[u]) if(v ^ from) ADD(w[v], w[u]), getans(v, u);
}
inline void solve(){
    scanf("%lld", &n);
    for(int i = 1; i <= n; ++i) to[i].clear(), w[i] = 0;
    for(int i = 1; i < n; ++i) scanf("%lld%lld", &u, &v), to[u].push_back(v), to[v].push_back(u);
    getl(1, 0);
    dfs(1, 0);
    w[1] = Ans = 0;
    for(int i = 2; i <= n; ++i) w[i] = (mod + 1 - w[i]) % mod;
    getans(1, 0);
    printf("%lld\n", Ans);
    // cout << smxd << endl;
}  
signed main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    for(int i = 1; i < N; ++i) inv[i] = qstp(i, mod - 2);
    cin >> typ >> T;
    while(T--) solve();
    return 0;
}