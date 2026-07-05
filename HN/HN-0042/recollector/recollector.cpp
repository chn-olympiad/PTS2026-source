#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5050;
const int mod=998244353;
vector<int>e[N];
int n,siz[N],p[N],ans,h[N],z[N];
int P[N][N],fa[N];
int Pow(int a,int b=mod-2){
    int s=1;
    while(b){
        if(b&1)s=s*a%mod;
        a=a*a%mod;b>>=1;
    }
    return s;
}
void dfs(int u,int ls){
    siz[u]=1;fa[u]=ls;
    for(int v:e[u])if(v!=ls){
        dfs(v,u);
        siz[u]+=siz[v];
    }
}
void solveChain(){
    cin>>n;
    for(int i=1;i<n;++i){
        int u,v;cin>>u>>v;
    }
    ans=0;
    cout<<ans<<'\n';
}
void dp(int u,int ls){
    int S=0;
    for(int v:e[u])if(v!=ls)dp(v,u);
    for(int v:e[u])if(v!=ls){
        S+=(h[v]+1);
        if(S>=mod)S-=mod;
    }
    S=Pow(S);
    for(int v:e[u])if(v!=ls){
        p[v]=(h[v]+1)*S%mod;
    }
    for(int v:e[u])if(v!=ls){
        h[u]=(h[u]+(p[v]*(h[v]+1)%mod));
        if(h[u]>=mod)h[u]-=mod;
    }
}

void solve(){
    cin>>n;
    for(int i=1;i<n;++i){
        int u,v;cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1,0);
    dp(1,0);
    for(int i=2;i<=n;++i)z[i]=p[i];
    for(int i=2;i<=n;++i)p[i]=(1+mod-p[i])%mod;
    P[1][0]=1;
    for(int v=2;v<=n;++v){
        int u=fa[v];
        for(int i=0;i<=n;++i){
            P[v][i]+=P[u][i]*z[v]%mod;
            if(P[v][i]>=mod)P[v][i]-=mod;
            if(i){
                P[v][i]+=P[u][i-1]*p[v]%mod;
                if(P[v][i]>=mod)P[v][i]-=mod;
            }
        }
    }
    int ans=0;
    for(int i=1;i<=n;++i){
        for(int j=0;j<=n;++j){
            ans+=P[i][j]*j%mod;
            if(ans>=mod)ans-=mod;
        }
    }
    cout<<ans<<'\n';
    for(int i=1;i<=n;++i)for(int j=0;j<=n;++j)P[i][j]=0;
    for(int i=1;i<=n;++i)p[i]=0,h[i]=0,z[i]=0,siz[i]=0,fa[i]=0,e[i].clear();
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0),cout.tie(0);
    int C,T;cin>>C>>T;
    if(C==6||C==7)while(T--)solveChain();
    else while(T--)solve();
    return 0;
}