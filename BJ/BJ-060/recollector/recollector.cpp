#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5007,mod=998244353;
inline void Add(int &x,int y){x+=y;(x>=mod?x-=mod:x);}
int n;
int Inv[N];
inline void Init(){
    Inv[1]=1;
    for(int i=2;i<N;i++)Inv[i]=Inv[mod%i]*(mod-mod/i)%mod;
}
vector<int> E[N];
vector<int> Son[N];
int f[N],d[N],Dist[N],siz[N],dp[N][N];
inline void DFS1(int u){
    siz[u]=1;d[u]=d[f[u]]+1;
    Dist[u]=1;
    for(auto v:E[u]){
        if(v!=f[u]){
            Son[u].push_back(v);
            f[v]=u,DFS1(v);
            siz[u]+=siz[v];Dist[u]=max(Dist[u],Dist[v]+1);
        }
    }
}
int Low[N];
int ps[N],ss[N];
int Ans=0;
int F[N],ff[N],G[N];
inline int qpow(int a,int b){
    int Ans=1;
    while(b){
        if(b&1)Ans=Ans*a%mod;
        a=a*a%mod;b>>=1;
    }return Ans;
}
inline void Div(int *F,int n,int *G,int Low0,int m,int *H){
    for(int i=0;i<=n-Low0;i++)H[i]=F[i+Low0];
    int c=qpow(G[Low0],mod-2);
    for(int i=0;i<=n-m;i++){
        (H[i]*=c)%=mod;
        for(int j=Low0+1;j<=m;j++)Add(H[i+j-Low0],mod-H[i]*G[j]%mod);
    }
}
inline void DFS2(int u){
    if(!Son[u].size()){
        dp[u][1]=1;Low[u]=1;
        return;
    }
    for(auto v:Son[u])DFS2(v);
    for(int i=0;i<=siz[u];i++)F[i]=G[i]=ff[i]=0;
    F[0]=1;
    int s=0;
    for(auto v:Son[u]){
        for(int i=0;i<=s+Dist[v];i++)ff[i]=0;
        for(int i=0;i<=s;i++)for(int j=0;j<=Dist[v];j++){
            Add(ff[i+j],F[i]*dp[v][j]%mod);
        }
        s+=Dist[v];
        for(int i=0;i<=s;i++)F[i]=ff[i];
    }
    for(auto v:Son[u]){
        Div(F,s,dp[v],Low[v],Dist[v],G);
        for(int i=0;i<=s-Dist[v];i++){
            for(int j=0;j<=Dist[v];j++){
                Add(dp[u][j+1],G[i]*dp[v][j]%mod*Inv[i+j]%mod*j%mod);
                Add(Ans,G[i]*dp[v][j]%mod*Inv[i+j]%mod*i%mod*siz[v]%mod);
            }
        }
    }
    while(!dp[u][Low[u]])Low[u]++;
}
inline void slv(){
    cin>>n;
    F[0]=G[0]=ff[0]=0;
    for(int i=1;i<=n;i++){
        Low[i]=0;
        f[i]=d[i]=F[i]=G[i]=ff[i]=0,E[i].clear(),Son[i].clear();
        for(int j=0;j<=n;j++)dp[i][j]=0;
    }
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        E[u].push_back(v),E[v].push_back(u);
    }
    DFS1(1);Ans=0;DFS2(1);
    cout<<Ans<<endl;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    Init();
    int id,T;
    cin>>id>>T;
    while(T--)slv();
    return 0;
}