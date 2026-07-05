#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int c,T,n,mark[5005],ans,siz[5005],f[5005][5005],dp[5005],inv[5005];
vector<int> e[5005],g[5005],pre[5005][5005],suf[5005][5005],presiz[5005],sufsiz[5005];
void dfs_pre(int p,int fa){
    for(int i:e[p]){
        if(i==fa)continue;
        dfs_pre(i,p);
        g[p].push_back(i);
    }
}
void dfs(int p){
    if(!g[p].size()){
        siz[p]=1;
        f[p][1]=1;
        return ;
    }
    siz[p]=1;
    for(int i:g[p]){
        dfs(i);
        siz[p]+=siz[i];
    }
    for(int i=0;i<=g[p].size()+5;i++)pre[p][i].resize(siz[p]+5);
    presiz[p].resize(g[p].size()+5);
    pre[p][0][0]=1;
    for(int i=0;i<=g[p].size()+5;i++)suf[p][i].resize(siz[p]+5);
    sufsiz[p].resize(g[p].size()+5);
    suf[p][g[p].size()+1][0]=1;
    for(int i=0;i<g[p].size();i++){
        presiz[p][i+1]=presiz[p][i]+siz[g[p][i]];
        for(int j=0;j<=presiz[p][i];j++)for(int k=0;k<=siz[g[p][i]];k++)pre[p][i+1][j+k]=(pre[p][i+1][j+k]+pre[p][i][j]*f[g[p][i]][k])%mod;
    }
    for(int i=g[p].size();i>=1;i--){
        sufsiz[p][i]=sufsiz[p][i+1]+siz[g[p][i-1]];
        for(int j=0;j<=sufsiz[p][i+1];j++)for(int k=0;k<=siz[g[p][i-1]];k++)suf[p][i][j+k]=(suf[p][i][j+k]+suf[p][i+1][j]*f[g[p][i-1]][k])%mod;
    }
    for(int i=0;i<g[p].size();i++){
        for(int j=0;j<=presiz[p][i]+sufsiz[p][i+2];j++)dp[j]=0;
        for(int j=0;j<=presiz[p][i];j++)for(int k=0;k<=sufsiz[p][i+2];k++)dp[j+k]=(dp[j+k]+pre[p][i][j]*suf[p][i+2][k])%mod;
        for(int j=1;j<=siz[g[p][i]];j++){
            for(int k=0;k<=presiz[p][i]+sufsiz[p][i+2];k++){
                int x=f[g[p][i]][j]*dp[k]%mod*j%mod*inv[k+j]%mod;
                ans=(ans+x*(siz[p]-siz[g[p][i]]-1))%mod;
                f[p][j+1]=(f[p][j+1]+x)%mod;
            }
        }
    }
}
int ksm(int a,int b){
    int s=1,x=a;
    while(b){
        if(b&1)s=s*x%mod;
        x=x*x%mod;
        b>>=1;
    }
    return s;
}

signed main(){
    // freopen("recollector.in","r",stdin);
    // freopen("recollector.out","w",stdout);
    // ios::sync_with_stdio(0);
    // cin.tie(0),cout.tie(0);
    for(int i=1;i<=5000;i++)inv[i]=ksm(i,mod-2);
    cin>>c>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;i++){
            e[i].clear();siz[i]=0;
            g[i].clear();ans=0;
            for(int j=1;j<=n;j++)f[i][j]=0,pre[i][j].clear(),suf[i][j].clear();
            presiz[i].clear(),sufsiz[i].clear();
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs_pre(1,0);
        dfs(1);
        cout<<ans<<endl;
    }
    return 0;
}
/*
g++ test.cpp -o a -std=c++14 -O2 -static
./a < day1/recollector/recollector1.in > 1.out
diff 1.out day1/recollector/recollector1.ans -Bb
*/
