#include<bits/stdc++.h>
#define SX2026 using
#define RP namespace
#define PLUSPLUS std
//#define int long long
SX2026 RP PLUSPLUS;
#define debug(x) cout<<"clock="<<clock()<<" "<<#x<<"="<<(x)<<'\n'
inline int rd(){int x=0,f=1;char ch=getchar();for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;for(;isdigit(ch);ch=getchar())x=(x<<3)+(x<<1)+(ch^48);return x*f;}
constexpr int N=25,mod=998244353;
using ll=long long;
struct edge{int to,nxt;}e[N<<1];
int h[N],ecnt,dp[N][N],g[N][N],zbgl[N],n,ans[N],LYR[N],mxLYR[N];
void addedge(int u,int v){
    e[++ecnt]={v,h[u]};
    h[u]=ecnt;
}inline int ksm(int bas,int pw){
    int ans=1;
    while(pw){
        if(pw&1)ans=(1ll*ans*bas)%mod;
        bas=(1ll*bas*bas)%mod;
        pw>>=1;
    }return ans;
}inline int ny(int x){return ksm(x,mod-2);}
//int ans;
void dfscalc(int lyr,int x,vector<int>son,vector<int>nw){
    int scnt=son.size()-1;
    if(lyr>scnt){
        int sum=0,fac=1,facny=0,sumny=0;
//        debug(n);
//        cout<<"nw: ";
//        for(int i=1;i<=n;++i)cout<<nw[i]<<" \n"[i==n];
        for(int i=1;i<=scnt;++i)sum+=nw[i],fac=(1ll*fac*dp[son[i]][nw[i]])%mod;//,debug(dp[son[i]][nw[i]]);
        facny=ny(fac),sumny=ny(sum);
        if(fac==0)return;
        for(int i=1;i<=scnt;++i){
            dp[x][nw[i]+1]=(dp[x][nw[i]+1]+(1ll*fac*nw[i]%mod*sumny%mod))%mod;
            zbgl[son[i]]=(zbgl[son[i]]+(1ll*fac*nw[i]%mod*sumny%mod))%mod;
        }
        return;
    }for(int i=1;i<=mxLYR[son[lyr]]-LYR[son[lyr]]+1;++i)nw[lyr]=i,dfscalc(lyr+1,x,son,nw);

}void dfs1(int lyr,int u,int fa){
    LYR[u]=mxLYR[u]=lyr;
    vector<int>son,nw;
    son.push_back(0),nw.push_back(0);
    for(int i=h[u];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa)continue;
        son.push_back(v);
        nw.push_back(0);
        dfs1(lyr+1,v,u);
        mxLYR[u]=max(mxLYR[u],mxLYR[v]);
    }if(son.size()==1)dp[u][1]=1;
    else dfscalc(1,u,son,nw);
//    for(int i=1;i<=8;++i)cout<<"dp "<<u<<' '<<i<<' '<<dp[u][i]<<'\n';
}void dfs2(int u,int fa){
    if(fa){
        g[u][0]=1ll*g[fa][0]*zbgl[u]%mod;
       for(int i=1;i<=n;++i){
        g[u][i]=(1ll*g[fa][i-1]*(mod+1-zbgl[u])%mod+1ll*g[fa][i]*zbgl[u]%mod);
        ans[u]=(ans[u]+1ll*g[u][i]*i%mod)%mod;
        }
    }else{
        ans[u]=0,g[u][0]=1;
    }
    for(int i=h[u];i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa)continue;
        dfs2(v,u);
    }
}void solve(){
    memset(dp,0,sizeof dp);
    memset(g,0,sizeof g);
    memset(h,0,sizeof h);
    memset(zbgl,0,sizeof zbgl);
    memset(ans,0,sizeof ans);
    ecnt=0;
    n=rd();
    int ex=0;
    for(int i=1,u,v;i<n;++i)u=rd(),v=rd(),addedge(u,v),addedge(v,u);
    if(n>20)return cout<<"0\n",void();
    dfs1(1,1,0);
    dfs2(1,0);
    for(int i=1;i<=n;++i)ex=(ex+ans[i])%mod;
//    for(int i=1;i<=n;++i)debug(mxLYR[i]),debug(LYR[i]);
    cout<<ex<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    rd();int T=rd();
    while(T--)solve();
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
