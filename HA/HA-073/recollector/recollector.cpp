#include<bits/stdc++.h>
using namespace std;
auto IN = freopen("recollector.in", "r", stdin);
auto OUT = freopen("recollector.out", "w", stdout);
int mread(){
    int x = 0, f = 1;
    char c = getchar();
    while(c < '0' || c > '9'){
        if(c == '-'){
            f = -1;
        }
        c = getchar();
    }
    while(c >= '0' && c <= '9'){
        x = x * 10 + (c - '0');
        c = getchar();
    }
    return x * f;
}
const int N = 5005, MOD = 998244353;
int SID = mread(), t = mread();
int n;
vector<int> v[N];
int f[N][N];
int ksm(int x, int k){
    int ans = 1, now = x;
    while(k){
        if(k & 1){
            ans = 1ll * ans * now % MOD;
        }
        now = 1ll * now * now % MOD;
        k >>= 1;
    }
    return ans;
}
void add(int &x, int y){
    x += y;
    if(x >= MOD){
        x -= MOD;
    }
    return;
}
int s[N][N], siz[N], g[N], w[N], inv[N];
void dfs(int x, int fa){
    s[x][0] = 1;
    siz[x] = 0;
    w[x] = 0;
    int mi = 0;
    for(int y : v[x]){
        if(y == fa){
            continue;
        }
        dfs(y, x);
        for(int j = 1; j <= siz[y]; j ++){
            if(f[y][j]){
                mi += j;
                break;
            }
        }
        for(int i = 0; i <= siz[x]; i ++){
            for(int j = 1; j <= siz[y]; j ++){
                add(g[i + j], 1ll * s[x][i] * f[y][j] % MOD);
            }
        }
        siz[x] += siz[y];
        for(int i = 0; i <= siz[x]; i ++){
            s[x][i] = g[i];
            g[i] = 0;
        }
    }
    siz[x] ++;
    if(siz[x] == 1){
        f[x][1] = 1;
        return;
    }
    int lenx = 0;
    for(int i = siz[x]; i >= 0; i --){
        if(s[x][i]){
            lenx = i;
            break;
        }
    }
    for(int y : v[x]){
        if(y == fa){
            continue;
        }
        int leny = 0;
        for(int i = siz[y]; i >= 0; i --){
            if(f[y][i]){
                leny = i;
                break;
            }
        }
        int tmp = ksm(f[y][leny], MOD - 2);
        for(int i = lenx - leny; i >= 0; i --){
            g[i] = 1ll * s[x][i + leny] * tmp % MOD;
            for(int j = leny; j >= 1; j --){
                add(s[x][i + j], MOD - 1ll * g[i] * f[y][j] % MOD);
            }
        }
        w[y] = 1;
        for(int i = 0; i <= lenx - leny; i ++){
            for(int j = 1; j <= leny; j ++){
                add(f[x][j + 1], 1ll * g[i] * f[y][j] % MOD * j % MOD * inv[i + j] % MOD);
                add(w[y], MOD - 1ll * g[i] * f[y][j] % MOD * j % MOD * inv[i + j] % MOD);
            }
        }
        for(int i = 0; i <= lenx - leny; i ++){
            for(int j = 1; j <= leny; j ++){
                add(s[x][i + j], 1ll * g[i] * f[y][j] % MOD);
            }
            g[i] = 0;
        }
    }
    return;
}
signed main(){
    for(int i = 0; i < N; i ++){
        inv[i] = ksm(i, MOD - 2);
    }
    while(t --){
        memset(f, 0, sizeof(f));
        memset(s, 0, sizeof(s));
        n = mread();
        for(int i = 1; i <= n; i ++){
            v[i].clear();
        }
        for(int i = 1, x, y; i < n; i ++){
            x = mread(), y = mread();
            v[x].push_back(y), v[y].push_back(x);
        }
        dfs(1, 0);
        int ans = 0;
        for(int i = 1; i <= n; i ++){
            add(ans, 1ll * w[i] * siz[i] % MOD);
        }
        // for(int x = 1; x <= n; x ++){
        //     for(int i = 1; i <= siz[x]; i ++){
        //         printf("*** %d %d %d %d %d %d\n", x, i, f[x][i], s[x][i], w[x], siz[x]);
        //     }
        // }
        cout << ans << "\n";
    }
    return 0;
}