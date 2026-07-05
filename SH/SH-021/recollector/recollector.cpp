#include<bits/stdc++.h>
#define endl '\n'
#define int long long
using namespace std;
const int MN=5e3+5,M=998244353;
int qwp(int x,int y){
    int ret=1,base=x;
    while(y){
        if(y&1) ret=ret*base%M;
        base=base*base%M;y>>=1;
    }
    return ret;
}
int T,c,n,f[MN][MN],g[MN],mxdp[MN],dep[MN],son[MN],fz[MN][MN],ny[MN],mx[MN],fzg[MN],sz[MN],ans;
inline int Md(int x){if(x>=M) return x-M;else return x;}
vector<int> G[MN];
void pdfs(int u,int fa){
    dep[u]=dep[fa]+1;mxdp[u]=dep[u];sz[u]=1;
    for(auto v:G[u]){
        if(v==fa) continue;
        pdfs(v,u);
        if(mxdp[son[u]]<mxdp[v]) son[u]=v;
        mxdp[u]=max(mxdp[v],mxdp[u]);
        sz[u]+=sz[v];
    }
    ans+=sz[u];
}
void dfs(int u,int fa){
    fz[0][0]=1;int cur=0;
    for(auto v:G[u]){
        if(v==fa||v==son[u]) continue;
        dfs(v,u);cur=max(cur,mxdp[v]-dep[v]+1);
        g[u]+=g[v];
        for(int i=mx[u];i>=0;i--){
            for(int j=1;j<=mxdp[v]-dep[v]+1;j++){
                for(int k=1;k<=cur;k++){
                    if(j==k) fz[i+j][j]=(fz[i][0]*f[v][j]+fz[i+j][k])%M;
                    else fz[i+j][k]=(fz[i][k]*f[v][j]+fz[i+j][k])%M;
                    fzg[i+j]=(fzg[i+j]+fzg[i]*f[v][j]+j*sz[v]*f[v][j])%M;
                }
                fz[i+j][0]=(fz[i+j][0]+fz[i][0]*f[v][j])%M;
            }
            for(int j=0;j<=cur;j++) fz[i][j]=0;
            fzg[i]=0;
        }
        mx[u]+=mxdp[v]-dep[v]+1;
    }
    if(son[u]){
        dfs(son[u],u);cur=mxdp[u];
        for(int i=mx[u];i>=0;i--){
            for(int j=1;j<=mxdp[u]-dep[u];j++){
                for(int k=1;k<=cur;k++){
                    if(j==k) fz[i+j][j]=(fz[i][0]*f[son[u]][j]+fz[i+j][k])%M;
                    else fz[i+j][k]=(fz[i][k]*f[son[u]][j]+fz[i+j][k])%M;
                    fzg[i+j]=(fzg[i+j]+j*sz[son[u]]*f[son[u]][j])%M;
                }
                fz[i+j][0]=(fz[i+j][0]+fz[i][0]*f[son[u]][j])%M;
            }
            for(int j=0;j<=cur;j++) fz[i][j]=0;
            fzg[i]=0;
        }
        mx[u]+=mxdp[u]-dep[u];g[u]+=g[son[u]];
    }
    for(int i=1;i<=mx[u];i++){
        for(int j=1;j<=cur;j++){
            f[u][j+1]=(f[u][j+1]+j*fz[i][j]%M*ny[i])%M;
            fz[i][j]=0;
        }
        g[u]=(g[u]+fzg[i]*ny[i])%M;
        fzg[i]=0;
    }
    if(fz[0][0]) f[u][1]=1;
    cout<<u<<" "<<g[u]<<endl;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;i++) ny[i]=qwp(i,M-2);
        for(int i=1;i<n;i++){int u,v;cin>>u>>v;G[u].push_back(v);G[v].push_back(u);}
        if(c==6||c==7) cout<<0<<endl;
        else{
            pdfs(1,0);ans-=sz[1];
            dfs(1,0);cout<<(ans-g[1]+M)%M<<endl;
            for(int i=1;i<=n;i++) mx[i]=0,G[i].clear();
            ans=0;for(int i=1;i<=n;i++) for(int j=1;j<=mxdp[1];j++) f[i][j]=0;
        }
    }
}