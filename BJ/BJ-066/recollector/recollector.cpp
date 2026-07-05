#include<bits/stdc++.h>
using namespace std;
#define int long long 
#define pb push_back
#define inx(u) int I=h[(u)],v=edge[I].v;I;I=edge[I].nx,v=edge[I].v
const int MAXN=5010,Mod=998244353;
int read(){int x=0,f=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}while(c>='0'&&c<='9')x=(x<<1)+(x<<3)+(c^48),c=getchar();return x*f;}
struct Edge{int v,nx;}edge[MAXN<<1];int h[MAXN],CNT;void add_side(int u,int v){edge[++CNT]={v,h[u]};h[u]=CNT;edge[++CNT]={u,h[v]};h[v]=CNT;}
int Pow(int x,int y){int rt=1;while(y){if(y&1)rt=rt*x%Mod;x=x*x%Mod,y>>=1;}return rt;}void add(int &x,int y){x+=y;if(x>=Mod)x-=Mod;}
int n,siz[MAXN],f[MAXN][MAXN],g[MAXN][MAXN],t[MAXN],tg[MAXN],tf[MAXN][MAXN],tr[MAXN][MAXN];
int ny[MAXN];
void dfs(int u,int lst){
    vector<int>G;
    int sz=0;
    for(inx(u))if(v!=lst){
        dfs(v,u);
        G.pb(v);
        sz+=siz[v];
    }
    int sm=sz;
    reverse(G.begin(),G.end());
    for(int i=0;i<=sz;i++)tf[0][i]=1,t[i]=tg[i]=0;
    int tmp=0;
    for(auto v:G){
        tmp++;
        sz-=siz[v];
        for(int i=sz;i>=0;i--){
            tf[tmp][i]=tr[tmp][i]=0;
            for(int j=1;j<=siz[v];j++){
                int tp=i*ny[i+j]%Mod;
                tf[tmp][i]+=tf[tmp-1][i+j]*f[v][j]%Mod*tp%Mod,
                tr[tmp][i]+=tf[tmp-1][i+j]*g[v][j]%Mod*tp%Mod,
                tr[tmp][i]+=tr[tmp-1][i+j]*f[v][j]%Mod*tp%Mod;
            }
            tf[tmp][i]%=Mod,tr[tmp][i]%=Mod;
        }
    }
    t[0]=1;
    int tmp2=0;
    for(inx(u))if(v!=lst){
        tmp2++;
        for(int i=siz[u];i>=0;t[i]=tg[i]=0,i--)for(int j=1;j<=siz[v];j++){
            int pt=j*ny[i+j]%Mod;
            int tp=t[i]*f[v][j]%Mod*tf[tmp-tmp2][i+j]%Mod*pt%Mod;
            f[u][j+1]+=tp;
            g[u][j+1]+=tp*(sm-siz[v])%Mod;
            g[u][j+1]+=((tg[i]*f[v][j]%Mod+t[i]*g[v][j]%Mod)*tf[tmp-tmp2][i+j]+t[i]*f[v][j]%Mod*tr[tmp-tmp2][i+j])%Mod*pt%Mod;

            add(t[i+j],t[i]*f[v][j]%Mod);
            add(tg[i+j],tg[i]*f[v][j]%Mod);
            add(tg[i+j],t[i]*g[v][j]%Mod);
        }
        siz[u]+=siz[v];
    }
    siz[u]++;
    if(siz[u]==1)f[u][1]=1;
    for(int i=1;i<=siz[u];i++)f[u][i]%=Mod,g[u][i]%=Mod;
}
void slv(){for(int i=1;i<=n;i++)h[i]=siz[i]=0;CNT=1;
    n=read();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        add_side(u,v);
    }
    ny[0]=1;for(int i=1;i<=n;i++)ny[i]=Pow(i,Mod-2);
    memset(f,0,sizeof(f)),memset(g,0,sizeof(g));
    dfs(1,1);
    int ans=0;
    for(int i=0;i<=n;i++)add(ans,g[1][i]);
    printf("%lld\n",ans);
}
signed main(){
    freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
    int __=read(),_=read();while(_--)
    slv();
    cerr<<clock()*1.0/CLOCKS_PER_SEC<<"s\n";
    return 0;
}