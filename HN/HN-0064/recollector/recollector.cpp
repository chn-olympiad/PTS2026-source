#include<bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define mp make_pair
#define fi first
#define se second
#define pb push_back

using namespace std;

inline void read(int &x){
    x=0;int f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
    while(c>='0'&&c<='9'){x=(x<<1)+(x<<3)+(c-'0');c=getchar();}
    x*=f;
}
inline void write(int x){
    if(x<0){putchar('-');x=-x;}
    if(x==0)return ;
    write(x/10);putchar(x%10+'0');
}
inline void print(int x){if(x==0)putchar('0');else write(x);putchar('\n');}

const int N = 5010, mod = 998244353;

int n, m, ans;
vector<int> g[N], t[N];
int f[N][N], f1[N][N], f2[N][N], p[N], dep[N];
int siz[N], inv[N];

void dfs1(int x, int fa){
    siz[x] = 1;
    for(auto y : g[x]){
        if(y != fa) t[x].pb(y), dfs1(y, x), siz[x] += siz[y];
    }
}

void dfs(int x, int fa){
    siz[x] = 1;dep[x] = 1;
    bool tag = 0;
    for(auto y : t[x]){
        dfs(y, x);dep[x] = max(dep[x], dep[y] + 1);siz[x] += siz[y];
    }
    for(int id = 0; id < t[x].size(); id++) for(int i = 0; i <= siz[x]; i++) f1[id][i] = f2[id][i] = 0;
    siz[x] = 1;
    for(int id = 0; id < t[x].size(); id++){
        int y = t[x][id];
        tag = 1;dep[x] = max(dep[x], dep[y] + 1);
        if(siz[x] == 1){for(int i = 0; i <= siz[y]; i++) f1[id][i] = f[y][i];siz[x] += siz[y];continue;}
        siz[x] += siz[y];
        for(int i = 0; i <= siz[x]; i++){
            f1[id][i] = 0;
            for(int j = 0; j <= siz[y]; j++) f1[id][i] = (f1[id][i] + f1[id - 1][i - j] * f[y][j] % mod) % mod;
        }
    }
    siz[x] = 1;
    for(int id = t[x].size() - 1; id >= 0; id--){
        int y = t[x][id];
        tag = 1;dep[x] = max(dep[x], dep[y] + 1);
        if(siz[x] == 1){for(int i = 0; i <= siz[y]; i++) f2[id][i] = f[y][i];siz[x] += siz[y];continue;}
        siz[x] += siz[y];
        for(int i = 0; i <= siz[x]; i++){
            f2[id][i] = 0;
            for(int j = 0; j <= siz[y]; j++) f2[id][i] = (f2[id][i] + f2[id + 1][i - j] * f[y][j] % mod) % mod;
        }
    }
    if(!tag){f[x][1] = 1;return ;}
    int sum = 0;
    int ta = t[x].size();
    if(ta == 1){for(int i = 1; i <= siz[x]; i++) f[x][i] = f[t[x][0]][i - 1];f[x][0] = 0;return ;}
    for(int id = 0; id < t[x].size(); id++){
        int y = t[x][id];
        if(y == fa) continue;
        for(int j = 0; j <= siz[x]; j++) p[j] = 0;
        if(id == 0) for(int j = 0; j <= siz[x]; j++) p[j] = f2[id + 1][j];
        else if(id == ta - 1) for(int j = 0; j <= siz[x]; j++) p[j] = f1[id - 1][j];
        else for(int j = 0; j <= siz[x]; j++) for(int k = 0; k <= j; k++) p[j] = (p[j] + f1[id - 1][k] * f2[id + 1][j - k] % mod) % mod;
        for(int i = 0; i <= siz[x]; i++){
            for(int j = i - 1; j <= siz[x]; j++){
                f[x][i] = (f[x][i] + f[y][i - 1] * p[j - (i - 1)] % mod * inv[j] % mod * (i - 1) % mod) % mod;
            }
        }
        for(int i = 0; i <= siz[y]; i++){
            for(int j = i; j <= siz[x]; j++){
                if(f[y][i] == 0 || p[j - i] == 0) continue;
                ans = (ans + ((mod + 1 - f[y][i] * p[j - i] % mod * inv[j] % mod * i % mod) + mod) % mod * siz[y]) % mod;
            }
        }
    }
    return ;
}

void solve(){
    read(n);ans = 0;
    for(int i = 0; i <= n; i++){
        for(int j = 0; j <= n; j++) f2[i][j] = f1[i][j] = f[i][j] = 0;
        g[i].clear();t[i].clear();siz[i] = dep[i] = 0;
    }
    for(int i = 1, u, v; i < n; i++) read(u), read(v), g[u].pb(v), g[v].pb(u);
    dfs1(1, 0);dfs(1, 0);
    print(ans);
}
int qpow(int a, int b){
    int res = 1;
    while(b){
        if(b & 1) res = res * a % mod;
        b >>= 1;a = a * a % mod;
    }
    return res;
}


signed main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, t;read(c);read(t);
    inv[0] = 0;
    for(int i = 1; i < N; i++) inv[i] = qpow(i, mod - 2);
    while(t--) solve();
    return 0;
}
//20260307