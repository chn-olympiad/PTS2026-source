#include<bits/stdc++.h>
#define int long long
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
#define lowbit(x) ((x)&-(x))
#define mid ((l+r)>>1)
#define pii pair<int,int> 

using namespace std;
const int N=5e3+5,mod=998244353;
inline int read(){
    int x=0,f=1;char c=getchar();
    while(c<'0'||c>'9') {if(c=='-') f=-1;c=getchar();}
    while(c>='0'&&c<='9') {x=x*10+c-'0';c=getchar();}
    return f*x;
}
inline void print(int x){
    if(x>9) print(x/10);
    putchar(x%10+'0');
}
int qpow(int x,int b){
    int res=1;
    while(b){
        if(b&1) res=res*x%mod;
        x=x*x%mod;b>>=1; 
    }
    return res;
}
bool ST;
int fac[N],inv[N];
void init(int n){
    inv[0]=1;
    for(int i=1;i<=n;i++) inv[i]=qpow(i,mod-2);
    // fac[0]=1;
    // for(int i=1;i<=n;i++) fac[i]=fac[i-1]*i%mod;
    // inv[n]=qpow(fac[n],mod-2);
    // for(int i=n-1;i>=0;i--) inv[i]=inv[i+1]*(i+1)%mod;
}
int C(int n,int m){
    if(n<m||m<0) return 0;
    return fac[n]*inv[m]%mod*inv[n-m]%mod;
}
int n,f[N][N],g[N],sz[N],ans,dep[N],h[N],r[N];
vector<int> e[N];
bool ED;
void dfs(int u,int fa){
    sz[u]=1;f[u][1]=1;dep[u]=dep[fa]+1;
    ans+=dep[u]-1;
    
    f[u][0]=1,f[u][1]=0;
    for(int v:e[u]) {
        if(v==fa) continue;
        dfs(v,u);
        for(int i=0;i<=sz[u]+sz[v];i++) g[i]=0;
        for(int i=sz[u];i>=0;i--) {
            for(int j=1;j<=sz[v];j++) {
                (g[i+j]+=f[u][i]*f[v][j])%=mod;
            }
        }
        sz[u]+=sz[v];
        for(int i=0;i<=sz[u];i++) {
            f[u][i]=g[i];
        }
    }
    for(int i=0;i<=sz[u];i++) h[i]=0;
    for(int v:e[u]) {
        if(v==fa) continue;
        int cnt=sz[v];
        while(!f[v][cnt]) cnt--;
        int Inv=qpow(f[v][cnt],mod-2);
        // cerr<<"u,v="<<u<<' '<<v<<' '<<cnt<<'\n';;
        // for(int i=0;i<=sz[u];i++) cerr<<f[u][i]<<' ';cerr<<'\n';
        // for(int i=0;i<=sz[v];i++) cerr<<f[v][i]<<' ';cerr<<'\n';
        for(int i=0;i<=sz[u];i++) r[i]=0;
        for(int i=sz[u];i>=cnt;i--) {

            int w=f[u][i]*Inv%mod;
            r[i-cnt]=w;
            if(!w) continue;
            for(int j=0;j<=cnt;j++) {
                f[u][i-cnt+j]=(f[u][i-cnt+j]-f[v][j]*w%mod+mod)%mod; 
            }
            // (f[u][i-cnt]+=w)%=mod;
            // break;
            // cerr<<": ";
            // for(int j=0;j<=sz[u];j++) cerr<<f[u][i]<<' ';cerr<<'\n';
        }
        for(int i=0;i<=sz[u];i++) f[u][i]=r[i];
        // for(int i=0;i<=sz[u];i++) cerr<<f[u][i]<<' ';cerr<<'\n';cerr<<'\n';

        for(int i=0;i<=sz[u]-sz[v];i++) {
            for(int j=1;j<=sz[v];j++) {
                ans=(ans-f[v][j]*j%mod*inv[i+j]%mod*f[u][i]%mod*sz[v]%mod+mod)%mod;
                (h[j+1]+=f[v][j]*j%mod*inv[i+j]%mod*f[u][i])%=mod;
            }
        }
        

        for(int i=0;i<=sz[u];i++)  g[i]=0;
        for(int i=sz[u]-sz[v];i>=0;i--) {
            for(int j=1;j<=sz[v];j++) {
                (g[i+j]+=f[u][i]*f[v][j])%=mod;
            }
        }
        for(int i=0;i<=sz[u];i++) f[u][i]=g[i];
        
    }
    if(e[u].size()==1) h[1]=1; 
    for(int i=0;i<=sz[u];i++) f[u][i]=h[i];
    
}
void solve(){
    n=read();
    for(int i=1;i<=n;i++) e[i].clear();
    for(int i=1;i<n;i++) {
        int u=read(),v=read();
        e[u].push_back(v);
        e[v].push_back(u);
    }
    ans=0;
    dfs(1,0);
    print(ans);putchar('\n');
}
signed main(){
    // cerr<<(&ED-&ST)/1048576.0<<'\n';
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init(N-1);
    int c=read(),T=read();
    while(T--) {
        solve();
    }
    return 0;
}
/*
g++ recollector.cpp -o 1 -std=c++14 -O2
*/
//Win@2026SX_Day1#AK!