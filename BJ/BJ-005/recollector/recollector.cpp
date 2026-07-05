#include <iostream>
#include <vector>
using namespace std;
const int p = 998244353,MAXN = 5005;
int C,T,n,invs[MAXN],sum[MAXN],siz[MAXN];
vector <int> g[MAXN];
inline int qpow(int x,int y){
    if(!y){
        return 1;
    }
    int ret = qpow(x,y >> 1);
    ret = 1LL * ret * ret % p;
    if(y & 1){
        ret = 1LL * ret * x % p;
    }
    return ret;
}
struct poly{
    int len,a[MAXN];
    inline int& operator[](int x){
        return a[x];
    }
}f[MAXN],tmpf;
inline poly operator*(poly& x,poly& y){
    poly ret;
    ret.len = x.len + y.len;
    for(int i = 0;i <= ret.len;i++){
        ret[i] = 0;
    }
    for(int i = 0;i <= x.len;i++){
        for(int j = 0;j <= y.len;j++){
            ret[i + j] = (ret[i + j] + 1LL * x[i] * y[j]) % p;
        }
    }
    while(ret.len && !ret[ret.len]){
        ret.len--;
    }
    return ret;
}
inline poly operator/(poly x,poly& y){
    poly ret;
    ret.len = x.len - y.len;
    for(int i = 0;i <= ret.len;i++){
        ret[i] = 0;
    }
    int inv = qpow(y[y.len],p - 2);
    for(int i = x.len;i >= y.len;i--){
        int tmp = 1LL * x[i] * inv % p;
        ret[i - y.len] = tmp;
        for(int j = y.len;~j;j--){
            x[i - y.len + j] = (x[i - y.len + j] + p - 1LL * y[j] * tmp % p) % p;
        }
    }
    while(ret.len && !ret[ret.len]){
        ret.len--;
    }
    return ret;
}
inline void dfs(int pos,int fa){
    siz[pos] = 1;
    for(int i = 0;i < g[pos].size();i++){
        int u = g[pos][i];
        if(u != fa){
            dfs(u,pos);
            siz[pos] += siz[u];
        }
    }
    if(siz[pos] == 1){
        f[pos].len = 1;
        f[pos][1] = 1;
        return;
    }
    tmpf.len = 0;
    tmpf[0] = 1;
    for(int i = 0;i < g[pos].size();i++){
        int u = g[pos][i];
        if(u != fa){
            tmpf = tmpf * f[u];
        }
    }
    f[pos].len = tmpf.len + 1;
    for(int i = 0;i <= f[pos].len;i++){
        f[pos][i] = 0;
    }
    for(int i = 0;i < g[pos].size();i++){
        int u = g[pos][i];
        if(u != fa){
            tmpf = tmpf / f[u];
            for(int j = 0;j <= tmpf.len;j++){
                for(int k = 0;k <= f[u].len;k++){
                    int tmp = 1LL * tmpf[j] * f[u][k] % p * k % p * invs[j + k] % p;
                    f[pos][k + 1] = (f[pos][k + 1] + tmp) % p;
                    sum[u] = (sum[u] + p - tmp) % p;
                }
            }
            tmpf = tmpf * f[u];
        }
    }
    while(f[pos].len && !f[pos][f[pos].len]){
        f[pos].len--;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> C >> T;
    while(T--){
        cin >> n;
        for(int i = 1;i <= n;i++){
            g[i].clear();
            invs[i] = qpow(i,p - 2);
            sum[i] = 1;
        }
        for(int i = 1;i < n;i++){
            int u,v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1,0);
        int ans = 0;
        for(int i = 2;i <= n;i++){
            ans = (ans + 1LL * sum[i] * siz[i]) % p;
        }
        cout << ans << '\n';
    }
    return 0;
}
