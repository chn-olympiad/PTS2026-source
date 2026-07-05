#include<bits/stdc++.h>
#define IOS cin.tie(0),cout.tie(0),ios::sync_with_stdio(0)
#define ll long long
#define db double
#define PII pair<int,int>
#define PLL pair<ll,ll>
#define MS(x,y) memset(x,y,sizeof(x))
#define MC(x,y) memcpy(x,y,sizeof(x))
#define pb push_back
#define eb emplace_back
#define lb(x) ((x)&(-(x)))
using namespace std;
const int N=5e3+20,M=1e5+20;
const ll INF=1e18,mod=998244353;
ll qpow(ll x,ll y){
    ll Ans=1;
    for(;y;y>>=1,x=x*x%mod) if(y&1) Ans=Ans*x%mod;
    return Ans;
}
namespace H_H{
    int n;
    vector<int> to[N];
    int siz[N],dis[N],dep[N],inv[N],Dis[N];
    inline void dfs0(int u,int fa){
        siz[u]=1;dep[u]=dep[fa]+1;dis[u]=1;Dis[u]=(fa && to[u].size()==1)?1:1000000000;
        for(int v:to[u]){
            if(v==fa) continue;
            dfs0(v,u);
            siz[u]+=siz[v];dis[u]=max(dis[u],dis[v]+1);Dis[u]=min(Dis[u],Dis[v]+1);
        }
    }
    int id[N],pos[N],ssz[N];
    int f[N][N],pre[N][N],suf[N][N],P[N],h[N];
    inline void dfs1(int u,int fa){
        if(to[u].size()==1 && fa) return f[u][1]=1,void();
        for(int v:to[u]){
            if(v==fa) continue;
            dfs1(v,u);
        }
        int cnt=0,tr=0;
        for(int v:to[u]){
            if(v==fa) continue;
            id[v]=++cnt,pos[cnt]=v;ssz[cnt]=ssz[cnt-1]+dis[v];      
            tr+=Dis[v];     
        }
        pre[0][0]=1;
        for(int i=1;i<=cnt;i++){
            for(int k=0;k<=ssz[cnt];k++) pre[i][k]=0;
            for(int k=1;k<=ssz[i];k++){
                pre[i][k]=0;
                for(int s=1;s<=min(dis[pos[i]],k);s++){
                    pre[i][k]+=1ll*pre[i-1][k-s]*f[pos[i]][s]%mod;
                    if(pre[i][k]>=mod) pre[i][k]-=mod;
                }
            }
        }
        for(int i=1;i<=ssz[cnt];i++) suf[cnt+1][i]=0;
        suf[cnt+1][0]=1;
        for(int i=cnt;i;i--){
            for(int k=0;k<=ssz[cnt];k++) suf[i][k]=0;
            for(int k=1;k<=ssz[cnt]-ssz[i-1];k++){
                suf[i][k]=0;
                for(int s=1;s<=min(dis[pos[i]],k);s++){
                    suf[i][k]+=1ll*suf[i+1][k-s]*f[pos[i]][s]%mod;
                    if(suf[i][k]>=mod) suf[i][k]-=mod;
                }
            }
        }
        if(cnt==1){
            h[pos[1]]=1;
            for(int i=1;i<=dis[u];i++) f[u][i]=f[pos[1]][i-1];
            return ;
        }
        for(int i=1;i<=cnt;i++){
            int v=pos[i];
            for(int k=0;k<=ssz[cnt];k++) P[k]=0;
            for(int kl=0;kl<=ssz[i-1];kl++){
                for(int kr=0;kr<=ssz[cnt]-ssz[i];kr++){
                    P[kl+kr]+=1ll*pre[i-1][kl]*suf[i+1][kr]%mod;
                    if(P[kl+kr]>=mod) P[kl+kr]-=mod;
                }
            }
            for(int j=2;j<=dis[u];j++){
                ll tp=f[u][j];
                for(int k=max(tr,j);k<=ssz[cnt];k++){
                    f[u][j]+=1ll*f[v][j-1]*(j-1)%mod*inv[k]%mod*P[k-(j-1)]%mod;
                    if(f[u][j]>=mod) f[u][j]-=mod;
                }
                h[v]+=1ll*(f[u][j]-tp+mod)%mod;
                while(h[v]>=mod) h[v]-=mod;
            }
        }
    }
    int g[N][N];
    inline void dfs2(int u,int fa){
        for(int v:to[u]){
            if(v==fa) continue;
            for(int i=0;i<dep[v];i++){
                g[v][i]=1ll*(1-h[v]+mod)*g[u][i]%mod;
                if(i) g[v][i]+=1ll*g[u][i-1]*h[v]%mod;
                if(g[v][i]>=mod) g[v][i]-=mod;
            }
            dfs2(v,u);
        }
    }
    inline void init(){
        for(int i=1;i<=n;i++) to[i].clear();
        MS(siz,0);MS(dis,0);MS(dep,0);MS(inv,0);
        MS(id,0);MS(pos,0);MS(ssz,0);
        MS(f,0);MS(pre,0);MS(suf,0);MS(P,0);MS(g,0);MS(h,0);
    }
    inline void solve(){
        cin>>n;init();
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            to[u].pb(v);
            to[v].pb(u);
        }
        for(int i=1;i<=n;i++) inv[i]=qpow(i,mod-2);
        dfs0(1,0);
        dfs1(1,0);
        g[1][0]=1;
        dfs2(1,0);
        ll ans=0;
        for(int i=1;i<=n;i++){
            for(int j=0;j<dep[i];j++){
                ans+=1ll*(dep[i]-1-j)*g[i][j]%mod;
                if(ans>=mod) ans-=mod;
            }
        }
        cout<<ans<<"\n";
    }
    int main(){
        int c,T;cin>>c>>T;
        while(T--) solve();
        return 0;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    IOS;H_H::main();
    return 0;
}
//run(){ g++ $1.cpp -o $1 -std=c++14 -O2 -Wall -Wextra -Wconversion -Wshadow && ./$1;}
//check(){ /usr/bin/time -f "%Us %MKB" ./$1;}
//-fsanitize=address,undefined,memory /