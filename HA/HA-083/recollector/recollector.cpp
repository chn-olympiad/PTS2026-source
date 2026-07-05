#include <bits/stdc++.h>
#define ll long long 

using namespace std;
const int N = 5005, mod = 998244353; 
int n, ds[N], siz[N]; 
vector <int> e[N]; 
struct frc {
    ll x, y; 
    friend frc operator * (const frc &a, const frc &b) {
        return (frc){a.x*b.x%mod, a.y*b.y%mod}; 
    }
    friend frc operator / (const frc & a, const frc & b) {
        return (frc){a.x*b.y%mod, a.y*b.x%mod}; 
    }
    friend frc operator + (const frc & a, const frc & b) {
        return (frc){(a.x*b.y+a.y*b.x)%mod, a.y*b.y%mod}; 
    }
    friend frc operator - (const frc & a, const frc & b) {
        return (frc){(a.x*b.y-a.y*b.x)%mod, a.y*b.y%mod}; 
    }
}f[N][N], g[N], tg[N], ans; 
ll qpow (ll x, ll y = mod-2) {
    ll res = 1;
    while (y) {
        if (y&1) res = res*x%mod;
        x = x*x%mod; y >>= 1;
    }
    return res; 
}

void dfs (int p, int fa) {
    ds[p] = 1; siz[p] = 1; 
    for (int i : e[p]) {
        if (i == fa) continue; 
        dfs(i, p); siz[p] += siz[i]; ds[p] = max(ds[p], ds[i]+1); 
    }
    if (siz[p] == 1) {
        f[p][1] = (frc){1, 1}; 
        return; 
    }
    for (int i = 1;i <= n;i++) g[i] = (frc){0, 1}, f[p][i] = (frc){0, 1}; 
    g[0] = (frc){1, 1}; f[p][0] = (frc){0, 1}; 
    int sz = 0; 
    for (int i : e[p]) {
        if (i == fa) continue; 
        for (int j = sz;j >= 0;j--) {
            for (int z = 1;z <= ds[i];z++) {
                g[j+z] = g[j+z]+(g[j]*f[i][z]); 
            }
            g[j] = (frc){0, 1}; 
        }
        sz += ds[i]; 
    }
    // cout << "CHECK:" << p << endl; 
    // for (int i = 0;i <= sz;i++) cout << g[i].x << "/" << g[i].y << " "; cout << endl; 
    for (int i : e[p]) {
        if (i == fa) continue; 
        for (int j = 0;j <= sz;j++) tg[j] = g[j]; 
        for (int j = sz-ds[i];j >= 0;j--) {
            frc k = tg[j+ds[i]]/f[i][ds[i]]; 
            // cout << "CHECK:" << p << " " << i << " " << j << " " << k.x << "/" << k.y << endl; 
            for (int z = 1;z <= ds[i];z++) tg[j+z] = tg[j+z]-k*f[i][z];
            for (int z = 1;z <= ds[i];z++) {
                // frc ks = (frc){j*siz[i], z+j}*k*f[i][z]; 
                // cout << "CHECK:" << p << " " << i << " " << j << " " << z << " " << ks.x << "/" << ks.y << " " << k.x << "/" << k.y << endl;
                ans = ans+(frc){j*siz[i], z+j}*k*f[i][z]; 
                f[p][z+1] = f[p][z+1]+(k*f[i][z]*(frc){z, z+j}); 

            }
        }
    }
    // for (int i = 0;i <= ds[p];i++) cout << f[p][i].x << "/" << f[p][i].y << " "; cout << endl; 
    // cout << "ANS:" << ans.x << "/" << ans.y << endl; 
}

void solve () {
    cin >> n; 
    for (int i = 1;i <= n;i++) e[i].clear(); 
    ans = (frc){0, 1}; 
    for (int i = 1;i < n;i++) {
        int x, y; cin >> x >> y; 
        e[x].push_back(y); e[y].push_back(x); 
    }
    dfs(1, 0); 
    ll ss = ans.x*qpow(ans.y)%mod; 
    ss = (ss+mod)%mod; 
    cout << ss << "\n"; 
}

int main () {
    freopen("recollector.in", "r", stdin); 
    freopen("recollector.out", "w", stdout); 
    int c, T; cin >> c >> T; 
    while (T--) solve(); 
    return 0; 
}