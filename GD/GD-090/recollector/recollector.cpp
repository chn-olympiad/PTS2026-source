#include<bits/stdc++.h>
using namespace std;
const int N=5000,mod=998244353;
#define norm(x) ((x)>=mod?(x)-mod:(x))
inline void add(int &x,int y){(x+=y)>=mod&&(x-=mod);}
inline void sub(int &x,int y){(x-=y)<0&&(x+=mod);}
int fpow(int a,int b=mod-2){
    int r=1;
    while(b){
        if(b&1)r=1ll*r*a%mod;
        a=1ll*a*a%mod;
        b>>=1;
    }
    return r;
}
int inv[N+5];
int n;
vector<int> to[N+5];
int lw[N+5],up[N+5],sz[N+5],hs[N+5],f[N+5][N+5],g[N+5][N+5];
int tp[N+5];
int Ans[N+5];
void Ins(int x,int ed){
    for(int i=0;i<=sz[x];i++)tp[i]=g[x][i];
    for(int i=0;i<=sz[x]+sz[ed];i++)g[x][i]=0;
    for(int i=0;i<=sz[x];i++)
        for(int j=lw[ed];j<=up[ed];j++)
            add(g[x][i+j],1ll*tp[i]*f[ed][j]%mod);
    sz[x]+=sz[ed];
}
void Era(int x,int ed){
    sz[x]-=sz[ed];
    for(int i=0;i<=sz[x];i++)tp[i]=0;
    int c=fpow(f[ed][lw[ed]]);
    tp[0]=1ll*g[x][lw[ed]]*c%mod;
    for(int i=1;i<=sz[x];i++){
        tp[i]=g[x][i+lw[ed]];
        for(int j=max(i-up[ed]+lw[ed],0);j<i;j++)sub(tp[i],1ll*tp[j]*f[ed][i+lw[ed]-j]%mod);
        tp[i]=1ll*tp[i]*c%mod;
    }
    for(int i=0;i<=sz[x];i++)g[x][i]=tp[i];
}
void dfs(int x=1,int fa=0){
    if((int)to[x].size()-(fa!=0)==0){
        sz[x]=1;
        f[x][0]=0;f[x][1]=1;
        lw[x]=up[x]=1;
        return;
    }
    lw[x]=n,up[x]=0,sz[x]=1;
    for(auto ed:to[x]){
        if(ed==fa)continue;
        dfs(ed,x);
        lw[x]=min(lw[x],lw[ed]+1);
        up[x]=max(up[x],up[ed]+1);
        sz[x]+=sz[ed];
        if(!hs[x]||sz[hs[x]]<sz[ed])hs[x]=ed;
    }
    g[x][0]=1,sz[x]=0;
    for(auto ed:to[x]){
        if(ed==fa||ed==hs[x])continue;
        Ins(x,ed);
    }
    for(int i=lw[hs[x]];i<=up[hs[x]];i++){
        for(int j=0;j<=sz[x];j++){
            add(f[x][i+1],1ll*f[hs[x]][i]*g[x][j]%mod*i%mod*inv[i+j]%mod);
            add(Ans[hs[x]],1ll*f[hs[x]][i]*g[x][j]%mod*j%mod*inv[i+j]%mod);
        }
    }
    Ins(x,hs[x]);
    for(auto ed:to[x]){
        if(ed==fa||ed==hs[x])continue;
        Era(x,ed);
        for(int i=lw[ed];i<=up[ed];i++){
            for(int j=0;j<=sz[x];j++){
                add(f[x][i+1],1ll*f[ed][i]*g[x][j]%mod*i%mod*inv[i+j]%mod);
                add(Ans[ed],1ll*f[ed][i]*g[x][j]%mod*j%mod*inv[i+j]%mod);
            }
        }
        Ins(x,ed);
    }
    sz[x]+=1;
}
int ans;
void dfs2(int x=1,int fa=0){
    add(Ans[x],Ans[fa]);
    add(ans,Ans[x]);
    for(auto ed:to[x])if(ed!=fa)dfs2(ed,x);
}
void tmain(){
    cin>>n;
    for(int i=1;i<=n;i++)to[i].clear(),lw[i]=up[i]=0,sz[i]=0,hs[i]=0,Ans[i]=0;
    for(int i=1;i<=n;i++)
        for(int j=0;j<=n;j++)
            f[i][j]=0;
    ans=0;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
    }
    dfs();dfs2();
    cout<<ans<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    // double clc=clock();
    inv[1]=1;for(int i=2;i<=N;i++)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
    int c,t;
    cin>>c>>t;
    while(t--)tmain();
    // cerr<<(clock()-clc)/CLOCKS_PER_SEC;
}