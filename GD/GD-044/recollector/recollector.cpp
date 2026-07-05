#include <bits/stdc++.h>
#define int long long
#define vector basic_string
#define pii array<int,2>
using namespace std;
int read(){
    int s=0,f=1;
    char ch=getchar();
    while(!isdigit(ch)){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        s=s*10+(ch-'0');
        ch=getchar();
    }
    return s*f;
}
namespace KLY{
    int n,dep[5010],f[5010][5010],g[5010],siz[5010],p[5010];
    vector<int>e[5010];
    int fac[5010],ifac[5010],inv[5010],ans;
    const int mod=998244353;
    int power(int a,int b){
        int ans=1;
        for(;b;b>>=1,a=a*a%mod) if(b&1) ans=ans*a%mod;
        return ans;
    }
    void dfs(int u,int fa){
        dep[u]=siz[u]=1;
        int res=0,ss=0;
        for(int v:e[u]){
            if(v==fa) continue;
            dfs(v,u);
            dep[u]=max(dep[u],dep[v]+1),siz[u]+=siz[v],res+=dep[v];
            ss++;
        }
        for(int i=0;i<=dep[u];i++) f[u][i]=0;
        if(siz[u]==1){
            f[u][1]=1;
            return ;
        }
        if(ss==1){
            for(int v:e[u]){
                if(v==fa) continue;
                for(int i=1;i<=dep[u];i++)
                    f[u][i]=f[v][i-1];
            }
            return ;
        }
        for(int i=0;i<=res;i++) g[i]=0;
        res=0,g[0]=1;
        for(int v:e[u]){
            if(v==fa) continue;
            for(int i=res;~i;i--){
                if(!g[i]) continue;
                for(int j=1;j<=dep[v];j++)
                    (g[i+j]+=g[i]*f[v][j]%mod)%=mod;
                g[i]=0;
            }
            res+=dep[v];
        }
        for(int v:e[u]){
            if(v==fa) continue;
            for(int i=res-dep[v],x=power(f[v][dep[v]],mod-2);i>=0;i--){
                p[i]=g[i+dep[v]]*x%mod;
                if(!p[i]) continue;
                for(int j=1,y;j<=dep[v];j++){
                    g[i+j]=(g[i+j]+mod-p[i]*f[v][j]%mod)%mod;
                    y=p[i]*f[v][j]%mod;
                    ans=(ans+y*i%mod*inv[i+j]%mod*siz[v]%mod)%mod,
                    f[u][j+1]=(f[u][j+1]+y*j%mod*inv[i+j]%mod)%mod;
                }
            }
            for(int i=res-dep[v];~i;i--){
                if(!p[i]) continue;
                for(int j=1;j<=dep[v];j++)
                    (g[i+j]+=p[i]*f[v][j]%mod)%=mod;
                p[i]=0;
            }
        }
    }
    void Solve(){
        n=read(),ans=0;
        for(int i=1;i<=n;i++) e[i].clear();
        for(int i=fac[0]=1;i<=n;i++) fac[i]=fac[i-1]*i%mod;
        ifac[n]=power(fac[n],mod-2);
        for(int i=n;i;i--) ifac[i-1]=ifac[i]*i%mod,inv[i]=ifac[i]*fac[i-1]%mod;
        for(int i=1,u,v;i<n;i++){
            u=read(),v=read();
            e[u]+=v,e[v]+=u;
        }
        dfs(1,0);
        printf("%lld\n",ans);
    }
}
int c,t;
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    // clock_t st=clock();
    c=read(),t=read();
    while(t--) KLY::Solve();
    // fprintf(stderr,"%.2lfs\n",(clock()-st)*1.0/CLOCKS_PER_SEC);
    return 0;
}