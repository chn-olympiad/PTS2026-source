#include <bits/stdc++.h>
using namespace std;
const int mod=998244353;
int dp[5005][5005];
vector<int>G[5005];
int dpL[5005][5005],dpR[5005][5005];
int ny[5005];
int sz[5005];
int lst1[5005],nxt1[5005];
int ndp[5005];
int n;
int ans;
int ksm(int a,int p){
    int ans=1;
    while(p){
        if(p&1)ans=1ull*ans*a%mod;
        a=1ull*a*a%mod;
        p>>=1;
    }
    return ans;
}
void Dfs(int pt,int fa){
    // cout<<'#'<<pt<<'\n';
    sz[pt]=1;
    int cnt_s=0;
    for(int i:G[pt])if(i!=fa){
        Dfs(i,pt);
        sz[pt]+=sz[i];
        cnt_s++;
    }
    if(cnt_s==0){
        dp[pt][1]=1;
        return;
    }
    vector<int>pos1;
    pos1.push_back(0);
    for(int j=1;j<=n;j++)dpL[0][j]=0;
    dpL[0][0]=1;
    int lst=0;
    for(int i:G[pt])if(i!=fa){
        for(int j=0;j<=n;j++)dpL[i][j]=0;
        for(int j=1;j<=n;j++)if(dp[i][j]!=0)for(int k:pos1){
            dpL[i][j+k]+=1ull*dp[i][j]*dpL[lst][k]%mod;
            if(dpL[i][j+k]>=mod)dpL[i][j+k]-=mod;
        }
        pos1.clear();
        for(int j=0;j<=n;j++)if(dpL[i][j]>0)pos1.push_back(j);
        lst1[i]=lst;
        lst=i;
    }
    pos1.clear();
    pos1.push_back(0);
    for(int j=1;j<=n;j++)dpR[0][j]=0;
    dpR[0][0]=1;
    int nxt=0;
    reverse(G[pt].begin(),G[pt].end());
    for(int i:G[pt])if(i!=fa){
        for(int j=0;j<=n;j++)dpR[i][j]=0;
        for(int j=1;j<=n;j++)if(dp[i][j]!=0)for(int k:pos1){
            dpR[i][j+k]+=1ull*dp[i][j]*dpR[nxt][k]%mod;
            if(dpR[i][j+k]>=mod)dpR[i][j+k]-=mod;
        }
        pos1.clear();
        for(int j=0;j<=n;j++)if(dpR[i][j]>0)pos1.push_back(j);
        nxt1[i]=nxt;
        nxt=i;
    }
    reverse(G[pt].begin(),G[pt].end());
    // cout<<pt<<":\n";
    // for(int i=0;i<=n;i++)cout<<dp2[i]<<' ';
    // cout<<'\n';
    // for(int i=0;i<=n;i++)cout<<BS[i]<<' ';
    // cout<<'\n';
    for(int i:G[pt])if(i!=fa){
        for(int j=0;j<=n;j++)ndp[j]=0;
        int lst=lst1[i],nxt=nxt1[i];
        vector<int>posL,posR;
        for(int j=0;j<=n;j++)if(dpL[lst][j]!=0)posL.push_back(j);
        for(int j=0;j<=n;j++)if(dpR[nxt][j]!=0)posR.push_back(j);
        for(int j:posL)for(int k:posR){
            ndp[j+k]+=1ull*dpL[lst][j]*dpR[nxt][k]%mod;
            if(ndp[j+k]>=mod)ndp[j+k]-=mod;
        }
        vector<int>nw_pos;
        for(int j=0;j<=n;j++)if(dp[i][j]!=0)nw_pos.push_back(j);
        int nw_smp=0;
        for(int j=0;j<=n;j++)if(ndp[j]!=0){
            for(int k:nw_pos){
                int p=1ull*dp[i][k]*ndp[j]%mod*k%mod*ny[j+k]%mod;
                dp[pt][k+1]+=p;
                if(dp[pt][k+1]>=mod)dp[pt][k+1]-=mod;
                nw_smp+=p;
                if(nw_smp>=mod)nw_smp-=mod;
            }
        }
        ans+=1ull*nw_smp*(sz[pt]-sz[i]-1)%mod;
        if(ans>=mod)ans-=mod;
    }
    // for(int j=0;j<=n;j++)cout<<dp[pt][j]<<' '<<dp_BS[pt][j]<<'\n';
}
void slv(){
    cin>>n;
    for(int i=1;i<=n;i++)for(int j=0;j<=n;j++)dp[i][j]=0;
    for(int i=1;i<=n;i++)G[i].clear();
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    ans=0;
    Dfs(1,0);
    cout<<ans<<'\n';
}
int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    for(int i=1;i<=5002;i++)ny[i]=ksm(i,mod-2);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,tc;
    cin>>c>>tc;
    while(tc--)slv();
    return 0;
}