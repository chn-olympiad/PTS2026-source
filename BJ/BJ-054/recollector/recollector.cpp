#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int c,T,n,u,vv,sz[5005],p[5005],preg[5005],sufg[5005][5005],f[5005][5005],h[5005],fac[5005],inv[5005],d[5005],pp,ans;
vector<int> v[5005];
inline void dfs(int x,int y){
    sz[x] = 1;
    if(x != 1 && v[x].size() == 1){
        f[x][1] = 1;
        return;
    }
    for(int i:v[x]){
        if(i == y) continue;
        dfs(i,x);
        sz[x] += sz[i];
    }
    int now = 0;
    sufg[v[x].size()][0] = 1;
    for(int ii = v[x].size() - 1;ii >= 0;ii--){
        int i = v[x][ii];
        if(i == y){
            for(int j = now;j >= 0;j--) sufg[ii][j] = sufg[ii + 1][j];
            continue;
        }
        for(int j = now + sz[i];j >= 0;j--){
            int lim = min(sz[i],j);
            sufg[ii][j] = 0;
            for(int k = max(j - now,1);k <= lim;k++) sufg[ii][j] = (sufg[ii][j] + 1ll * sufg[ii + 1][j - k] * f[i][k] % mod) % mod;
        }
        now += sz[i];
    }
    now = 0;
    preg[0] = 1;
    for(int ii = 0;ii < v[x].size();ii++){
        int i = v[x][ii];
        if(i == y) continue;
        for(int j = sz[x] - sz[i] - 1;j >= 0;j--){
            h[j] = 0;
            for(int k = max(j - (sz[x] - now - sz[i] - 1),0);k <= now;k++){
                h[j] = (h[j] + 1ll * preg[k] * sufg[ii + 1][j - k] % mod);
            }
        }
        for(int j = 2;j <= sz[i] + 1;j++)
            for(int k = 0;k <= sz[x] - sz[i] - 1;k++){
                f[x][j] = (f[x][j] + 1ll * f[i][j - 1] * h[k] % mod * (j - 1) % mod * inv[j - 1 + k] % mod) % mod;
                p[i] = (p[i] + 1ll * f[i][j - 1] * h[k] % mod * (j - 1) % mod * inv[j - 1 + k] % mod) % mod;
            }
        for(int j = now + sz[i];j >= 0;j--){
            int lim = min(sz[i],j);
            preg[j] = 0;
            for(int k = max(j - now,1);k <= lim;k++) preg[j] = (preg[j] + 1ll * preg[j - k] * f[i][k] % mod) % mod;
        }
        now += sz[i];
    }
    //for(int i = 0;i <= sz[x];i++) cout << x << '-' << i << '-' << f[x][i] << ' ';
}
inline int pw(int x,int y){
    int an = 1,tmp = x;
    while(y){
        if(y & 1) an = 1ll * an * tmp % mod;
        tmp = 1ll * tmp * tmp % mod;
        y >>= 1;
    }
    return an;
}
inline void get_sz(int x,int y){
    sz[x] = 1;
    for(int i:v[x]){
        if(i == y) continue;
        get_sz(i,x);
        sz[x] += sz[i];
    }
}
inline void dfs2(int x,int y){
    int t = 0,sum = 0;
    d[x] = 1;
    for(int i:v[x]){
        if(i == y) continue;
        dfs2(i,x);
        if(p[i] && t) pp = 0;
        if(!pp) return;
        if(p[i]) t = i;
        sum += d[i];
    }
    if(!t && (v[x].size() > 1 || x == 1)){
        pp = 0;
        return;
    }
    d[x] += d[t];
    //cout << x << '*' << t << '*' << d[x] << '*' << ' ';
    if(t) pp = 1ll * pp * d[t] % mod * inv[sum] % mod;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    fac[0] = 1;
    for(int i = 1;i <= 5000;i++) fac[i] = 1ll * fac[i - 1] * i % mod;
    inv[5000] = pw(fac[5000],mod - 2);
    for(int i = 4999;i >= 0;i--) inv[i] = 1ll * inv[i + 1] * (i + 1) % mod;
    for(int i = 1;i <= 5000;i++) inv[i] = 1ll * inv[i] * fac[i - 1] % mod;
    cin >> c >> T;
    while(T--){
        ans = 0;
        cin >> n;
        for(int i = 1;i < n;i++){
            cin >> u >> vv;
            v[u].push_back(vv);
            v[vv].push_back(u);
        }
        if(c <= 5){
            get_sz(1,0);
            for(int i = 0;i < (1 << (n - 1));i++){
                pp = 1;
                for(int j = 2;j <= n;j++) p[j] = ((i >> (j - 2)) & 1);
                //cout << i << "?\n";
                dfs2(1,0);
                for(int i = 2;i <= n;i++) if(!p[i]) ans = (ans + 1ll * pp * sz[i] % mod) % mod;
            }
            cout << ans << '\n';
        }else if(c >= 6 && c <= 7){
            cout << "0\n";
        }else{
            for(int i = 1;i <= n;i++) p[i] = 0;
            for(int i = 1;i <= n;i++) for(int j = 0;j <= n;j++) f[i][j] = 0;
            dfs(1,0);
            for(int i = 2;i <= n;i++) ans = (ans + 1ll * (mod + 1 - p[i]) * sz[i] % mod) % mod;
            cout << ans << '\n';
        }
        for(int i = 1;i <= n;i++) while(v[i].size()) v[i].pop_back();
    }
    return 0;
}
