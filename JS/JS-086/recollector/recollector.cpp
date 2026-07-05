#include<bits/stdc++.h>
using namespace std;
using LL = long long;
const int N = 5000 + 5;
const int mod = 998244353;
int inv[N];
int cc, tt;
int n, u, v;
int f[N][N], g[N][N];
LL sf[N], sg[N];
vector<int>e[N];
int siz[N], dep[N];

inline LL ksm(LL a,LL p){
    LL r = 1;
    while(p){
        if(p & 1) r = r * a % mod;
        p >>= 1;
        a = a * a % mod;
    }return r;
}
inline LL INV(int x){
    return ksm(x, mod - 2);
}


void dfs(int u,int fa){
    siz[u] = 1;
    for(auto v : e[u]){
        if(v == fa) continue;
        dfs(v, u); 
        dep[u] = max(dep[u], dep[v] + 1);
        siz[u] += siz[v];
    }
    if(siz[u] == 1){
        dep[u] = 1;
        g[u][1] = 1;
        return;
    }
    for(auto hson : e[u]){
        if(hson == fa) continue;
        for(int i = 1; i <= siz[u]; i++){
            sf[i] = 0;
            sg[i] = 0;
        }
        sf[0] = siz[u] - 1;
        sg[0] = 1;
        int sl = 0;
        for(auto v : e[u]){
            if(v == fa || v == hson) continue;
            for(int i = sl; i >= 0; i--){
                for(int l = dep[v]; l >= 1; l--){
                    sg[i + l] = (sg[i + l] + sg[i] * g[v][l]) % mod;
                    sf[i + l] = (sf[i + l] + (sg[i] * f[v][l] % mod + sf[i]) * g[v][l]) % mod;
                }
                sg[i] = sf[i] = 0;
            }
            sl += dep[v];
        }
        //cout << "hson = " << hson << endl;
        

        for(int i = 0; i <= sl; i++){
            for(int l = 1; l <= dep[hson]; l++){
                f[u][l + 1] = (1ll * f[u][l + 1] + 1ll * l * inv[i + l] % mod * (sg[i] * (f[hson][l] - siz[hson] + mod) % mod + sf[i]) % mod * g[hson][l]) % mod;
                g[u][l + 1] = (1ll * g[u][l + 1] + 1ll * l * inv[i + l] % mod * sg[i] % mod * g[hson][l]) % mod;
            }
        }
    }
    for(int i = 1; i <= dep[u]; i++){
        f[u][i] = f[u][i] * INV(g[u][i]) % mod;
    }
}

void solve(){
    cin >> n;
    for(int i = 1; i <= n; i++){
        e[i].clear(); dep[i] = 0;
        for(int j = 1; j <= n; j++){
            f[i][j] = g[i][j] = 0;
        }
    }
    for(int i = 1; i < n; i++){
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }

    dfs(1, 0);
    int ans = 0;
    for(int i = 1; i <= dep[1]; i++){
        //cout << f[1][i] << ' ';
        ans = (ans + 1ll * f[1][i] * g[1][i]) % mod;
    }//cout << '\n';
    cout << ans << '\n';
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    inv[0] = inv[1] = 1;
    for(int i = 2; i < N; i++){
        inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
    }
    cin >> cc >> tt;
    while(tt--) solve();

    //cout << 1.0 * clock() / CLOCKS_PER_SEC << 's' << endl;
    return 0;
}