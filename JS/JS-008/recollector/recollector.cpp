#include <bits/stdc++.h>
// #define int long long
using namespace std;
const int N=5005,mod=998244353;
int dp[5005][5005],g[5005][2],iv[5005],h[5005];
int mx[5005],n,f[5005][2],siz[5005],ans,tp[5005];
vector<int> vc[5005];
int qkp(int x,int y){
    int ret=1;
    while(y){
        if(y&1)ret=1ll*ret*x%mod;
        x=1ll*x*x%mod;
        y>>=1;
    }
    return ret;
}
int suf[5005][5005],s2[5005];
void dfs(int x,int fa){
    dp[x][0]=1,siz[x]=1;
    for(int y:vc[x])if(y!=fa)dfs(y,x);
    int sm=0;
    f[0][0]=1;
    for(int y:vc[x])if(y!=fa){
        siz[x]+=siz[y],mx[x]=max(mx[x],mx[y]);
        for(int j=0;j<=sm+mx[y];j++)g[j][0]=g[j][1]=0;
        for(int i=0;i<=sm;i++)for(int j=1;j<=mx[y];j++){
            for(int k=0;k<2;k++){
                g[i+j][k]=(g[i+j][k]+1ll*f[i][k]*dp[y][j]%mod)%mod;
                if(!k)g[i+j][1]=(g[i+j][1]+1ll*f[i][k]*dp[y][j]%mod*j%mod*siz[y]%mod)%mod;
            }
        }
        sm+=mx[y];
        for(int i=0;i<=sm;i++)f[i][0]=g[i][0],f[i][1]=g[i][1];
    }
    if(x>1)ans=(ans+siz[x])%mod;
    // for(int i=1;i<=sm;i++)cout<<x<<' '<<i<<' '<<f[i][1]<<'\n';
    for(int i=1;i<=sm;i++)ans=(ans+mod-1ll*f[i][1]*iv[i]%mod)%mod;    
    for(int i=0;i<=sm;i++)h[i]=f[i][1]=f[i][0]=0;
    for(int i=0;i<=mx[x]+1;i++)dp[x][i]=0;
    if(siz[x]==1){
        dp[x][1]=1,mx[x]=1;
        return ;
    }
    int tmp=0;
    reverse(vc[x].begin(),vc[x].end());
    h[0]=1;
    for(int y:vc[x])if(y!=fa){
        for(int i=0;i<=tmp;i++)suf[y][i]=h[i],h[i]=0;
        s2[y]=tmp;
        for(int i=0;i<=tmp;i++)for(int j=1;j<=mx[y];j++){
            h[i+j]=(h[i+j]+1ll*suf[y][i]*dp[y][j]%mod)%mod;
        }
        tmp+=mx[y];
    }
    reverse(vc[x].begin(),vc[x].end());
    tmp=0;
    for(int i=0;i<=sm;i++)h[i]=0;
    h[0]=1;
    for(int y:vc[x])if(y!=fa){
        for(int i=0;i<=tmp+s2[y];i++)tp[i]=0;
        for(int i=0;i<=tmp;i++)for(int j=0;j<=s2[y];j++)tp[i+j]=(tp[i+j]+1ll*h[i]*suf[y][j]%mod)%mod;
        for(int i=1;i<=mx[y];i++)for(int j=0;j<=tmp+s2[y];j++){
            // cout<<"##"<<i<<' '<<j<<' '<<1ll*dp[y][i]*tp[j]%mod*i%mod*iv[i+j]%mod<<'\n';
            dp[x][i+1]=(dp[x][i+1]+1ll*dp[y][i]*tp[j]%mod*i%mod*iv[i+j]%mod)%mod;
        }
        for(int i=0;i<=tmp;i++)tp[i]=h[i],h[i]=0;
        for(int i=0;i<=tmp;i++)for(int j=1;j<=mx[y];j++){
            h[i+j]=(h[i+j]+1ll*tp[i]*dp[y][j]%mod)%mod;
        }
        tmp+=mx[y];
    }
    mx[x]++;
    // for(int i=1;i<=mx[x];i++)cout<<"#"<<x<<' '<<i<<' '<<dp[x][i]<<'\n';
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)vc[i].clear(),mx[i]=0,iv[i]=qkp(i,mod-2);
    for(int i=1;i<n;i++){
        int x,y;
        cin>>x>>y;
        vc[x].push_back(y);
        vc[y].push_back(x);
    }
    ans=0;
    dfs(1,0);
    cout<<ans<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int id,tc;
    cin>>id>>tc;
    while(tc--)solve();
    return 0;
}