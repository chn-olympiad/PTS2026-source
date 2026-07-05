#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 5e3+5;
const ll mod = 998244353;

template<typename T>
T read(){
    T x = 0, f = 1;
    char c = getchar();
    while(!isdigit(c)){if(c == '-') f = -1; c = getchar();}
    while(isdigit(c)){x = (x << 1) + (x << 3) + (c ^ '0'); c = getchar();}
    return x * f;
}

template<typename T>
void write(T x){
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) write(x / 10);
    putchar(x % 10 + '0');
}

template<typename T>
T powmod(T a, ll p, T mod){
    T res = 1;
    while(p){
        if(p & 1) res = res * a % mod;
        a = a * a % mod;
        p >>= 1;
    }
    return res;
}

int n;
vector<int> g[maxn];

ll Inv[maxn];
ll dp[maxn]; // P(u -> fa[u] is heavy edge)
ll p[maxn][maxn]; // P(length of heavy chain u == l)
ll dp1[maxn][maxn]; // P(sum{l} == i)

int mxd[maxn];
int siz[maxn];

void dfs(int u, int f){
    int cnt = 0;
    siz[u] = 1; mxd[u] = 1;
    int son = 0, sz = 1, mx = 1;
    for(int v : g[u]){
        if(v == f) continue;
        dfs(v, u); son ++;
        sz += siz[v];
        mx = max(mx, mxd[v] + 1);
    }
    if(!son){
        mxd[u] = 1;
        p[u][1] = 1; return ;
    }
    for(int i = 0;i <= sz;i++) dp1[0][i] = 0;
    dp1[0][0] = 1; 
    int CNT = 0;
    for(int x : g[u]){
        if(x == f) continue;
        siz[u] = 0, mxd[u] = 1;
        int cnt = 0;
        for(int v : g[u]){
            if(v == f || v == x) continue;
            cnt ++;
            if(cnt >= CNT){
                for(int j = sz;j >= 0;j--) dp1[cnt][j] = 0;
                for(int i = 1;i <= mxd[v];i++){
                    if(p[v][i] == 0) continue;
                    for(int j = siz[u] + i;j >= i;j--){
                        dp1[cnt][j] = (dp1[cnt][j] + p[v][i] * dp1[cnt - 1][j - i] % mod) % mod;
                    }
                }
            }
            siz[u] += siz[v];
            mxd[u] = max(mxd[u], mxd[v] + 1);
        }
        ++CNT;
        for(int i = 1;i <= mxd[x];i++){
            ll P = 0;
            if(p[x][i] == 0) continue;
            for(int j = 0;j <= siz[u];j++){
                P = (P + Inv[j + i] * i % mod * dp1[cnt][j] % mod) % mod;
            }
            P = P * p[x][i] % mod;
            dp[x] = (dp[x] + P) % mod;
            p[u][i + 1] = (p[u][i + 1] + P) % mod;
        }
    }
    siz[u] = sz;
    mxd[u] = mx;
}

void Main(int _c){
    cin >> n;
    for(int i = 1;i < n;i++){
        int x, y; cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    for(int i = 1;i <= n;i++){
        Inv[i] = powmod<ll>(i, mod - 2, mod);
    }
    dfs(1, 0);
    ll ans = 0;
    for(int i = 2;i <= n;i++){
        ans = (ans + 1ll * siz[i] * ((1 + mod - dp[i]) % mod) % mod) % mod;
        // cout << dp[i] << ' ';
    }
    // cout << endl;
    cout << ans << '\n';
    for(int i = 0;i <= n;i++){
        g[i].clear();
        dp[i] = 0; mxd[i] = 0, siz[i] = 0;
        for(int j = 0;j <= n;j++){
            p[i][j] = 0;
            dp1[i][j] = 0;
        }
    }
}

int main(){
    ios::sync_with_stdio(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int _c, T;
    // clock_t st = clock();
    cin >> _c >> T;
    while(T--){
        Main(_c);
    }
    // cout << 1.0 * (clock() - st) / CLOCKS_PER_SEC << endl;
}

// O(???) ??
// fuzadu weizhi;
// gufen weizhi;
// AFO