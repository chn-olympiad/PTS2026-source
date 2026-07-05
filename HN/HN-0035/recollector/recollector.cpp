#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int kmaxn=5005,mod=998244353;
int ksm(int x,int y){
    int w=1;
    while(y){
        if(y&1)w=w*x%mod;
        y>>=1;x=x*x%mod;
    }
    return w;
}
int idT,T;
int ans=0,n,sz[kmaxn],dr[kmaxn],dp[kmaxn][kmaxn];//i对应的往下的链长度为j的期望
vector<int>to[kmaxn];
int p[kmaxn],ni[kmaxn],r[kmaxn][kmaxn];
void dfs(int x,int f){
    for(int i=0;i<kmaxn;i++)dp[x][i]=0;dr[x]=0;
    int Ma=0;memset(r[x],0,sizeof(r[x]));
    r[x][0]=1;
    //合并积
    int son=0;sz[x]=1;
    for(int i:to[x]){
        if(i==f)continue;
        dfs(i,x);son++;
        sz[x]+=sz[i];
        ans=(ans+sz[i])%mod;
        for(int j=0;j<=Ma;j++)p[j]=r[x][j];
        for(int j=0;j<=Ma+dr[i];j++)r[x][j]=0;
        for(int j=0;j<=Ma;j++){
            for(int k=1;k<=dr[i];k++){
                r[x][j+k]=(r[x][j+k]+p[j]*dp[i][k])%mod;
            }
        }
        Ma+=dr[i];
    }
    for(int i:to[x]){
        if(i==f)continue;
        //撤回操作
        int t0=0;
        while(!dp[i][t0]&&t0<kmaxn-1)t0++;
        for(int j=0;j<=Ma-t0;j++)p[j]=r[x][j+t0];
        int np=ksm(dp[i][t0],mod-2);
        //知道前部一共多少项0就位移多少
        int rl=Ma-dr[i];//实际上只有多少项
        for(int j=0;j<=rl;j++){
            p[j]=(p[j]*np)%mod;
            for(int k=t0+1;k<=dr[i];k++){
                p[j+k-t0]=(p[j+k-t0]-p[j]*dp[i][k]%mod+mod)%mod;
            }
        }
//        for(int j=0;j<=rl;j++)cout<<p[j]<<" ";        cout<<"\n";
        //重新加操作
        dr[x]=max(dr[x],dr[i]+1);
        int ad=0;
//        cout<<x<<" "<<i<<" "<<Ma<<" "<<dr[i]<<"?\n";
        for(int j=(son>1?1:0);j<=rl;j++){
            for(int k=1;k<=dr[i];k++){
//                cout<<p[j]<<" "<<dp[i][k]<<" "<<j+k<<" "<<k<<"!!\n";
                (dp[x][k+1]+=p[j]*dp[i][k]%mod*ni[j+k]%mod*k%mod)%=mod;
                (ad+=p[j]*dp[i][k]%mod*ni[j+k]%mod*k%mod)%=mod;
            }
        }
        ans=(ans-ad*sz[i]%mod+mod)%mod;
    }
    if(!son){
        dp[x][1]=1;dr[x]=1;
    }
}
void Solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        to[i].clear();
    }
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        to[u].push_back(v);
        to[v].push_back(u);
    }
    ans=0;
    dfs(1,0);
    cout<<ans<<"\n";
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    for(int i=0;i<kmaxn;i++)ni[i]=ksm(i,mod-2);
    cin>>idT>>T;
    while(T--){
        Solve();
    }
    return 0;
}