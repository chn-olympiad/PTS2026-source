#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int n,dp[5005][5005];
int p[5005][5005],dep[5005],siz[5005];
int q[5005];//q[v]: p[the edge v to fa[v] is light edge]
vector<int>G[5005];
int ksm(int a,int q){
    int res=1;
    while(q){
        if(q&1)res=res*a%mod;
        a=a*a%mod;
        q>>=1;
    }
    return res;
}
int dd[5005];
void dfs(int u,int fa){
    dep[u]=siz[u]=1;
    if(G[u].size()==1&&u!=1){
        p[u][1]=1;
        return;
    }
    dp[u][0]=1;
    for(int i=0;i<G[u].size();i++){
        int v=G[u][i];
        if(v==fa)continue;
        dfs(v,u);siz[u]+=siz[v];
        dep[u]=max(dep[v]+1,dep[u]);
        for(int j=siz[u]-1;j>=1;j--){
            dp[u][j]=0;
            for(int k=1;k<=dep[v]&&j-k>=0;k++){
                dp[u][j]=(dp[u][j]+dp[u][j-k]*p[v][k]%mod)%mod;
            }
        }
        dp[u][0]=0;
        // cout<<u<<"->"<<v<<" : ";
        // for(int j=1;j<=siz[u];j++)cout<<dp[u][j]<<" ";
        // cout<<endl;
    }
    for(int i=0;i<G[u].size();i++){
        int v=G[u][i];
        if(v==fa)continue;
        for(int j=0;j<=siz[u];j++)dd[j]=0;
        memset(dd,0,sizeof(dd));
        for(int j=siz[u];j>=dep[v];j--){
            int B=dp[u][j]*ksm(p[v][dep[v]],mod-2)%mod;
            // cout<<"**"<<dp[u][j]<<" "<<B<<endl;
            dd[j-dep[v]]=B;
            for(int k=0;k<dep[v];k++){
                dp[u][j-k]+=mod-B*p[v][dep[v]-k]%mod;
                dp[u][j-k]%=mod;
            }
        }
        // cout<<u<<" "<<v<<" : ";
        // for(int j=1;j<=siz[u];j++)cout<<dp[u][j]<<" ";
        // cout<<endl;
        // for(int j=1;j<=)
        for(int j=2;j<=dep[v]+1;j++){
            for(int k=0;k<=siz[u];k++){
                int D=ksm(k+j-1,mod-2);
                p[u][j]=(p[u][j]+p[v][j-1]*dd[k]%mod*(j-1)%mod*D%mod)%mod;
                q[v]+=p[v][j-1]*dd[k]%mod*k%mod*D%mod;
                // cout<<u<<" "<<j<<"->"<<p[u][j]<<" q:"<<p[v][j-1]*dd[u][k]%mod*D%mod<<endl;
            }
        }
        q[v]%=mod;
        for(int j=siz[u];j>=1;j--){
            dp[u][j]=0;
            for(int k=1;k<=dep[v]&&k<j;k++){
                dp[u][j]=(dp[u][j]+dd[j-k]*p[v][k]%mod)%mod;
            }
        }
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)G[i].clear(),q[i]=0;
    for(int i=1;i<=n;i++)for(int j=0;j<=n;j++)dp[i][j]=p[i][j]=0;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs(1,0);
    int ans=0;
    for(int i=2;i<=n;i++){
        ans+=q[i]*siz[i]%mod;
    }
    cout<<ans%mod<<endl;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int T;cin>>T;cin>>T;
    while(T--)solve();
}