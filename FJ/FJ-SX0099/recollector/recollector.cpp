#include <bits/stdc++.h>
using namespace std;
inline int read(){//no minus
    int r = 0;
    char c = getchar();
    while(c < '0' || c > '9') c = getchar();
    while('0' <= c && c <= '9') r = (r << 1) + (r << 3) + (c ^ '0'),c = getchar();
    return r;
}
const long long lty = 998244353;
inline long long qp(long long x,long long y){
    long long r = 1;
    while(y){
        (y & 1) && (r = r * x % lty);
        x = x * x % lty;
        y >>= 1;
    }
    return r;
}
vector<int> g[5005];
vector<long long> dp[5005],h;
long long el[5005],/*pf[5005][5005],sf[5005][5005],*/iv[5005];
int d[5005],sz[5005];
int c,t,n;
inline void rc(vector<long long>&x,vector<long long>&y,vector<long long>&r){
    int xs = x.size() - 1;
    int ys = y.size() - 1;
    r.resize(xs + ys + 1);
    //if(xs > ys) swap(xs,ys),swap(x,y);
    for(int i = 0;i <= xs + ys;i++){
        r[i] = 0;
        int lim = min(i,xs);
        for(int j = 0;j <= lim;j++){
            r[i] = (r[i] + x[j] * y[i - j]) % lty;
        }
    }
}


void dfs(int p,int fa){
    int isn = g[p].size() - (bool)fa;
    vector<vector<long long> > pf(isn + 2);
    vector<vector<long long> > sf(isn + 2);
    //vector<int> pd[isn + 2];
    //vector<int> sd[isn + 2];
    //printf("\n{%d:\n",p);
    d[p] = 0;
    sz[p] = 1;
    pf[0].push_back(1);
    int sn = 0;
    int dh = 0;
    for(int y : g[p]){
        if(y == fa) continue;
        //printf(".%d\n",y);
        dfs(y,p);
        sn++;
        /*for(int i = dh + d[y];~i;i--){
            f[i] = f[i] * dp[y][0] % lty;
            int lim = min(i,d[y]);
            for(int j = 1;j <= lim;j++) f[i] += f[i - j] * dp[y][j] % lty;
        }*/
        rc(pf[sn - 1],dp[y],pf[sn]);
        d[p] = max(d[p],d[y]);
        (dh += d[y]);
        //printf("pd%d\n",pd[sn]);
        sz[p] += sz[y];
    }
    sf[sn + 1].push_back(1);
    int dsn = sn + 1,ddh = 0;
    for(int i = g[p].size() - 1;~i;i--){
        int y = g[p][i];
        if(y == fa) continue;
        dsn--;
        rc(sf[dsn + 1],dp[y],sf[dsn]);
        (ddh += d[y]);
        //printf("sd%d\n",sd[dsn]);
    }
    //for(int i = 0;i <= dh;i++) printf(" %lld ",f[i]);puts("");
    d[p]++;
    dp[p].resize(d[p] + 1);
    dsn = 0;
    for(int y : g[p]){
        if(y == fa) continue;
        /*long long i1 = qp(dp[y][1],lty - 2);
        if(dp[y][1])
        h[sn - 1] = f[sn] * i1 % lty;

        for(int i = sn;i <= cc;i++){
            h[i] = f[i + 1];
            for(int j = sn - 1;j < i;j++) h[i] -= h[j] * dp[y][i + 1 - j] % lty;
            h[i] = (h[i] % lty + lty) * i1 % lty;
        }*/

        dsn++;int cc = dh - d[y];
        //for(int i = 0;i <= cc;i++) h[i] = 0;

        rc(pf[dsn - 1],sf[dsn + 1],h);
        //printf("%d?\n",cc == pd[dsn - 1] + sd[dsn + 1]);
        //for(int i = 0;i <= pd[dsn - 1];i++) printf("p!,%lld\n",pf[dsn - 1][i]);
        //for(int i = 0;i <= sd[dsn + 1];i++) printf("s!,%lld\n",sf[dsn + 1][i]);
        //for(int i = 1;i <= cc;i++) printf("h!,%lld\n",h[i]);
        for(int i = 1;i <= d[y];i++){
            long long o = 0;
            for(int j = sn - 1;j <= cc;j++){
                o += (dp[y][i] * i % lty) * h[j] % lty * iv[i + j] % lty;
                o %= lty;
            }
            //printf("/%d %d %lld\n",y,i,o);
            dp[p][i + 1] = (dp[p][i + 1] + o) % lty;
            el[y] = (el[y] + o) % lty;
        }
        el[y] = (lty + 1 - el[y]) % lty;
    }
    if(!sn){
        dp[p][1] = 1;
    }
    //puts("o:");for(int i = 1;i <= d[p];i++) printf("%lld ",dp[p][i]);puts("");
    //printf("\n%d}:\n",p);
}
inline void sv(){
    n = read();
    for(int i = 1;i <= n;i++) g[i].clear(),el[i] = 0,dp[i].clear();
    memset(d,0,sizeof(d));
    memset(sz,0,sizeof(sz));
    for(int i = 1;i < n;i++){
        int x = read(),y = read();
        g[x].push_back(y);
        g[y].push_back(x);
    }
    dfs(1,0);
    long long ans = 0;
    for(int i = 2;i <= n;i++) ans += el[i] * sz[i] % lty;//printf("e:%lld\n",el[i]);
    printf("%lld\n",ans % lty);
}
// chongmanyihan.
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    c = read(),t = read();
    for(int i = 1;i <= 5000;i++) iv[i] = qp(i,lty - 2);
    //printf(" %lld ;",iv[2] * 2 % lty);
    while(t--) sv();
    return 0;
}















































