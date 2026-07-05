#include<bits/stdc++.h>
const int mod=998244353;
using namespace std;
#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<21,stdin),p1==p2)?EOF:*p1++)
char buf[1<<23],*p1=buf,*p2=buf;
int read(){int p=0,flg=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-') flg=-1;c=getchar();}while(c>='0'&&c<='9'){p=p*10+c-'0';c=getchar();}return p*flg;}
int c,T,n,siz[5010],inv[5010],f[5010][5010],g[5010][5010],h[5010],mxd[5010],sizd[5010];vector<int>e[5010];
int qpow(int x,int y){int ans=1;for(;y;y>>=1,x=1ll*x*x%mod) if(y&1) ans=1ll*ans*x%mod;return ans;}
void solve(){
    n=read();for(int i=1;i<=n;i++) e[i].clear(),inv[i]=qpow(i,mod-2);for(int i=1;i<n;i++){int u=read(),v=read();e[u].push_back(v);e[v].push_back(u);}
    int ans=0;
    function<void(int,int)>dfs=[&](int u,int fa){
        mxd[u]=siz[u]=1;
        for(int i=1;i<=n;i++) f[u][i]=0;
        if(e[u].size()==1&&e[u][0]==fa){f[u][1]=1;return ;}
        for(auto v:e[u]) if(v^fa) dfs(v,u),mxd[u]=max(mxd[u],mxd[v]+1),siz[u]+=siz[v];
        for(auto v:e[u]) if(v^fa){
            sizd[u]=g[u][1]=1;
            for(auto w:e[u]) if(w^fa&&w^v){
                for(int i=1;i<=sizd[u];i++) for(int j=1;j<=mxd[w];j++) (h[i+j]+=1ll*g[u][i]*f[w][j]%mod)%=mod;
                sizd[u]+=mxd[w];for(int i=1;i<=sizd[u];i++) g[u][i]=h[i],h[i]=0;
            }
            int P=0;
            for(int o=1;o<=mxd[v];o++){
                int res=0;
                for(int i=1;i<=sizd[u];i++) (res+=1ll*o*inv[o+i-1]%mod*f[v][o]%mod*g[u][i]%mod)%=mod;
                (P+=res)%=mod;(f[u][o+1]+=res)%=mod;
            }
            for(int i=1;i<=sizd[u];i++) g[u][i]=0;
            (ans+=1ll*(1-P+mod)%mod*siz[v]%mod)%=mod;
        }
    };dfs(1,0);cout<<ans<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
    c=read();T=read();while(T--) solve();
    return 0;
}