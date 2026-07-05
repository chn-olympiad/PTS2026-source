#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
long long qpow(long long x,long long y){
    long long res=1;
    for(x%=mod;y;y>>=1,x=x*x%mod)
        if(y&1)
            res=res*x%mod;
    return res;
}
struct node{int p,f;}f[5010][5010],g[5010][5010],h[5010],tmp[5010];
vector<int>e[5010];
int cid,T;
int n,Maxdep[5010],inv[5010],siz[5010];
void dfs(int now,int fa){
    int sizd=0;
    siz[now]=1,Maxdep[now]=1;
    g[now][0]={1,0};
    for(int to:e[now])
        if(to!=fa){
            dfs(to,now);
            siz[now]+=siz[to];
            Maxdep[now]=max(Maxdep[now],Maxdep[to]+1);
            for(int i=0;i<=sizd;i++)tmp[i]=g[now][i];
            for(int i=0;i<=sizd+Maxdep[to];i++)g[now][i]={0,0};
            for(int i=0;i<=sizd;i++)if(tmp[i].p)
                for(int j=1;j<=Maxdep[to];j++)
                    g[now][i+j]={
                        (g[now][i+j].p+1ll*tmp[i].p*f[to][j].p)%mod,
                        (g[now][i+j].f+1ll*tmp[i].p*f[to][j].f+1ll*tmp[i].f*f[to][j].p)%mod,
                    };
            sizd+=Maxdep[to];
        }
    for(int i=1;i<=Maxdep[now];i++)f[now][i]={0,0};
    //for(int i=0;i<=sizd;i++)
    //    cerr<<"! "<<now<<' '<<i<<' '<<g[now][i].p<<' '<<g[now][i].f<<'\n';
    for(int to:e[now])
        if(to!=fa){
            for(int i=0;i<=sizd;i++)tmp[i]=g[now][i];
            long long w=qpow(f[to][Maxdep[to]].p,mod-2);
            for(int i=sizd-Maxdep[to];i>=0;i--){
                h[i].p=1ll*tmp[i+Maxdep[to]].p*w%mod;
                h[i].f=(tmp[i+Maxdep[to]].f+2ll*mod-1ll*h[i].p*f[to][Maxdep[to]].f)%mod*w%mod;
                for(int j=1;j<=Maxdep[to];j++)
                    tmp[i+j]={
                        (tmp[i+j].p+mod-1ll*h[i].p*f[to][j].p)%mod,
                        (tmp[i+j].f+2ll*mod-1ll*h[i].p*f[to][j].f-1ll*h[i].f*f[to][j].p)%mod,
                    };
            }
            //for(int i=0;i<=sizd-Maxdep[to];i++)
            //    cerr<<"& "<<now<<' '<<to<<' '<<i<<' '<<h[i].p<<' '<<h[i].f<<'\n';
            for(int i=0;i<=sizd-Maxdep[to];i++)if(h[i].p)
                for(int j=1;j<=Maxdep[to];j++){
                    int qwq=1ll*inv[i+j]*j%mod;
                    int w=(1ll*qwq*h[i].p%mod*f[to][j].p)%mod;
                    f[now][j+1]={
                        (f[now][j+1].p+w)%mod,
                        (f[now][j+1].f+1ll*qwq*h[i].p%mod*f[to][j].f+1ll*qwq*h[i].f%mod*f[to][j].p+1ll*w*(siz[now]-siz[to]-1))%mod
                    };
                }
        }
    if(siz[now]==1)
        f[now][1]={1,0};
    //for(int i=1;i<=Maxdep[now];i++)
    //    cerr<<"# "<<now<<' '<<i<<' '<<f[now][i].p<<' '<<f[now][i].f<<'\n';
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)e[i].clear();
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1,0);
    int res=0;
    for(int i=1;i<=Maxdep[1];i++)
        (res+=f[1][i].f)%=mod;
    cout<<(res+mod)%mod<<'\n';
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    for(int i=1;i<=5000;i++)inv[i]=qpow(i,mod-2);
    for(cin>>cid>>T;T;T--)solve();
    return 0;
}