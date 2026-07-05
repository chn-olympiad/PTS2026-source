#include<bits/stdc++.h>
using namespace std;
#define db(x...) fprintf(stderr,x)
using ll=long long;
const ll Q=998244353;
const int N=5005;
int T,tid;
int n;
vector<int> e[N];
ll f[N][N],inv[N];
struct node{
    ll p,e;
    node operator * (node t){
        return {p*t.p%Q,(e*t.p+p*t.e)%Q};
    }
    node operator +=(node t){
        p+=t.p,p>=Q?p-=Q:0;
        e+=t.e,e>=Q?e-=Q:0;
        return *this;
    }
}x[N],y[N];
namespace BF{
    const int M=1505;
    ll g[M][M],ans,h[M][M];
    int sz[N],hig[N];
    void dfs(int u,int fa){
        bool son=0;
        sz[u]=1,hig[u]=1;
        for(auto v:e[u])
            if(v^fa) dfs(v,u),son=1,sz[u]+=sz[v],hig[u]=max(hig[u],hig[v]+1);
        if(!son){
            f[u][1]=1;
            return ;
        }
        int szu=0,hu=0;
        for(int i=0;i<=n;++i) x[i]=y[i]={0,0};
        x[0]={1,0};
        for(auto v:e[u])
            if(v^fa){
                // db("---%d\n",v);
                int szv=sz[v],w=sz[u]-szv-1,hv=hig[v];
                for(int i=0;i<=szu;++i)
                    if(x[i].p||x[i].e)
                        for(int j=1;j<=hv;++j) y[i+j]+=x[i]*(node){f[v][j],f[v][j]*w%Q*j%Q};//,db("%d:%lld %d*%d\n",i+j,f[v][j],w,j);
                szu+=szv;
                for(int j=0;j<=szu;++j) x[j]=y[j],y[j]={0,0};//,db("%d:%lld,%lld\n",j,x[j].p,x[j].e);
            }
        // db("---- %d ----!!!!!!\n",u);
        for(int i=1;i<=szu;++i) (ans+=x[i].e*inv[i])%=Q,x[i]={0,0};//,db("x %d:%lld %lld??\n",i,x[i].p,x[i].e);

        for(int i=0;i<=szu;++i)
            for(int j=0;j<=szu;++j) g[i][j]=0;
        g[0][0]=1;
        szu=0;
        hu=0;
        for(auto v:e[u])
            if(v^fa){
                // db("merge %d %d\n",u,v);
                int szv=sz[v],hv=hig[v];
                for(int i=0;i<=szu;++i)
                    for(int j=1;j<=hv;++j){
                        // db("%d:%lld??\n",j,f[v][j]);
                        (h[i+j][0]+=g[i][0]*f[v][j])%=Q;
                        (h[i+j][j+1]+=g[i][0]*f[v][j])%=Q;
                        for(int l=1;l<=hu;++l) (h[i+j][l]+=g[i][l]*f[v][j])%=Q;//,db("%d %d:%lld\n",i+j,l,g[i][l]*f[v][j]%Q);
                    }
                szu+=szv,hu=max(hu,hv+1);
                for(int i=0;i<=szu;++i)
                    for(int j=0;j<=hu;++j) g[i][j]=h[i][j],h[i][j]=0;//,db("g(%d,%d)=%lld\n",i,j,g[i][j]);
            }
        for(int i=0;i<=hu;++i) f[u][i]=0;
        for(int i=1;i<=szu;++i)
            for(int j=1;j<=hu;++j) (f[u][j]+=g[i][j]*inv[i]%Q*(j-1))%=Q,g[i][j]=0;//,db("%d:add %lld\n",j,g[i][j]*inv[i]%Q*(j-1)%Q);
        // for(int i=1;i<=hu;++i) db("f(%d,%d)=%lld\n",u,i,f[u][i]);
    }
    void slv(){
        ans=0;
        dfs(1,0);
        printf("%lld\n",ans);
    }
}
void slv(){
    cin>>n;
    for(int i=1;i<=n;++i) e[i].clear();
    int u,v;
    for(int i=1;i<n;++i){
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if(n<=1500){
        BF::slv();
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0);
    inv[0]=inv[1]=1;
    for(int i=2;i<N;++i) inv[i]=Q-inv[Q%i]*(Q/i)%Q;
    cin>>tid>>T;
    while(T--) slv();
    fclose(stdin);
    fclose(stdout);
    return 0;
}
//10:16
