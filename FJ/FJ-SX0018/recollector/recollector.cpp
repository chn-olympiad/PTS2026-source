#include<bits/stdc++.h>

using namespace std;

const int N = 5009, M = 2*N+9, P = 998244353, B = 15;

int Tid, T;
int n;
int he[N], ne[M], to[M], ecnt;

void add(int x, int y){
    ne[++ecnt] = he[x];
    he[x] = ecnt;
    to[ecnt] = y;
}

long long f[N][N];
int siz[N];
long long g[N], g2[N];
long long ans;
long long inv[N];

void init(){
    inv[0] = inv[1] = 1;
    for(int i = 2; i < N; i++) inv[i] = (P-P/i) * inv[P%i] % P;
}

long long tf[N];
int nwx, nws[B];
int a[N], m;
long long asd;
int cc;
long long h[B][N];

void solve(int l, int r){
    if(l == r){
        long long tp = 0;
        int y = a[l];
        for(int i = 1; i <= siz[y]; i++){
            for(int j = 0; j <= nws[cc]; j++){
                (tp += f[y][i] * h[cc][j] % P * i % P * inv[i+j] % P) %= P;
                (f[nwx][i+1] += f[y][i] * h[cc][j] % P * i % P * inv[i+j] % P) %= P;
            }
        }
        (ans += (1-tp) * siz[y]) %= P;
        return ;
    }

    int mid = (l+r)/2;
    cc++;

    memset(h[cc], 0, sizeof(h[cc]));
    nws[cc] = nws[cc-1];
    for(int i = 0; i <= nws[cc]; i++) h[cc][i] = h[cc-1][i];
    for(int o = l; o <= mid; o++){
        int y = a[o];
        for(int i = nws[cc]; i >= 0; i--){
            for(int j = 1; j <= siz[y]; j++){
                (h[cc][i+j] += h[cc][i] * f[y][j]) %= P;
            }
            h[cc][i] = 0;
        }
        nws[cc] += siz[y];
    }
    solve(mid+1, r);

    memset(h[cc], 0, sizeof(h[cc]));
    nws[cc] = nws[cc-1];
    for(int i = 0; i <= nws[cc]; i++) h[cc][i] = h[cc-1][i];
    for(int o = mid+1; o <= r; o++){
        int y = a[o];
        for(int i = nws[cc]; i >= 0; i--){
            for(int j = 1; j <= siz[y]; j++){
                (h[cc][i+j] += h[cc][i] * f[y][j]) %= P;
            }
            h[cc][i] = 0;
        }
        nws[cc] += siz[y];
    }
    solve(l, mid);

    cc--;
}

void dfs(int x, int fa){
    siz[x] = 1;
    memset(f[x], 0, sizeof(f[x]));
    for(int o = he[x]; o; o = ne[o]){
        int y = to[o];
        if(y == fa) continue;
        dfs(y, x);
        siz[x] += siz[y];
    }
    if(siz[x] == 1){
        f[x][1] = 1;
        return ;
    }
    m = 0;
    for(int o = he[x]; o; o = ne[o]){
        int y = to[o];
        if(y == fa) continue;
        a[++m] = y;
    }
    reverse(a+1, a+1+m);
    nwx = x;
    cc = 0;
    nws[0] = 0;
    memset(h[0], 0, sizeof(h[0]));
    h[0][0] = 1;
    solve(1, m);
    // for(int o = he[x]; o; o = ne[o]){
    //     int y = to[o];
    //     if(y == fa) continue;
    //     int sy = (siz[x]-siz[y]);
    //     memset(g, 0, sizeof(long long)*(sy+3));
    //     memset(g2, 0, sizeof(long long)*(sy+3));
    //     g[0] = 1;
    //     for(int oo = he[x]; oo; oo = ne[oo]){
    //         int z = to[oo];
    //         if(z == fa || z == y) continue;
    //         for(int i = sy; i >= 0; i--){
    //             g[i] = 0;
    //             for(int j = 1; j <= siz[z] && i-j >= 0; j++){
    //                 (g[i] += g[i-j] * f[z][j]) %= P;
    //             }
    //         }
    //     }
    //     long long tp = 0;
    //     for(int i = 1; i <= siz[y]; i++){
    //         for(int j = 0; j <= (siz[x]-siz[y]); j++){
    //             (tp += f[y][i] * g[j] % P * i % P * inv[i+j] % P) %= P;
    //             (f[x][i+1] += f[y][i] * g[j] % P * i % P * inv[i+j] % P) %= P;
    //         }
    //     }
    //     (ans += (1-tp) * siz[y]) %= P;
    // }
}

void W(){
    ans = 0;
    ecnt = 0;
    memset(he, 0, sizeof(he));
    scanf("%d", &n);
    for(int i = 1, x = 0, y = 0; i < n; i++){
        scanf("%d%d", &x, &y);
        add(x, y); add(y, x);
    }
    dfs(1, 0);
    ans %= P; ans += P; ans %= P;
    printf("%lld\n", ans);
}

int main(){

    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    init();
    scanf("%d%d", &Tid, &T);
    while(T--) W();

    return 0;
}