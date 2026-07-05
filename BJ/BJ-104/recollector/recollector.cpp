#include<bits/stdc++.h>
#define int long long
#define mod 998244353
#define me(x) memset(x,0,sizeof(x));
using namespace std;
int cc,t;
int n;
vector<int>v[5005];
int fa[5005];
int dp[5005][5005];
int pw(int x,int y){
    if(!y)return 1;
    int res=pw(x,y/2);
    if(y&1)return res*res%mod*x%mod;
    else return res*res%mod;
}
int ny[5005];
int fp[5005],sz[5005];
int hp[5005],gp[5005],np[5005];
int ans=0,cct=0;
void dfs(int x){
    dp[x][0]=1;sz[x]=0;
    int cnt=0;
    for(int i=0;i<v[x].size();i++){
        if(v[x][i]==fa[x])continue;
        fa[v[x][i]]=x;dfs(v[x][i]);
    }
    fp[0]=1;
    for(int i=v[x].size()-1;i>=0;i--){
        if(v[x][i]==fa[x])continue;
        int vv=v[x][i];
        cnt++;
        for(int i=0;i<=sz[x]+sz[vv];i++)np[i]=0;
        for(int i=sz[x];i>=0;i--){
            for(int j=sz[vv];j>=0;j--){
                np[i+j]=(np[i+j]+fp[i]*dp[vv][j])%mod;
            }
        }
        for(int i=0;i<=sz[x]+sz[vv];i++)fp[i]=np[i];
        sz[x]+=sz[vv];
    }
    for(int i=0;i<=n;i++)hp[i]=0;
    int mmd=0;
    for(int j=sz[x];j>=0;j--){
        if(fp[j]){
            mmd=j;
            break;
        }
    }
    for(int i=0;i<v[x].size();i++){
        if(v[x][i]==fa[x])continue;
        int vv=v[x][i];
        for(int i=0;i<=sz[x];i++)np[i]=fp[i];
        int md=0;
        for(int j=sz[vv];j>=0;j--){
            if(dp[vv][j]){
                md=j;
                break;
            }
        }
        int pp=pw(dp[vv][md],mod-2);
        for(int j=mmd;j>=md;j--){
            int c=np[j]*pp%mod;gp[j-md]=c;
            for(int k=j;k>=j-md;k--)np[k]=(np[k]-c*dp[vv][k-(j-md)])%mod;
        }
        for(int i=0;i<=mmd-md;i++){
            for(int j=1;j<=md;j++){
                int p=ny[i+j]*j%mod*gp[i]%mod*dp[vv][j]%mod;
                hp[j+1]+=p;ans+=p*(sz[x]-sz[vv])%mod;
            }
        }
    }
    sz[x]++;
    if(sz[x]==1)hp[1]=1;
    for(int i=0;i<=sz[x];i++)dp[x][i]=hp[i]%mod;
}
void work(){
    cin>>n;
    for(int i=1;i<n;i++){
        int x,y;cin>>x>>y;v[x].push_back(y);v[y].push_back(x);
    }
    dfs(1);
    cout<<(ans%mod+mod)%mod<<'\n';
    for(int i=1;i<=n;i++)v[i].clear();
    me(fa);me(dp);me(hp);me(sz);me(fp);me(gp);ans=0;
    //cerr<<cct<<' ';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    for(int i=1;i<=5000;i++)ny[i]=pw(i,mod-2);
    cin>>cc>>t;
    while(t--){
        work();
    }
    return 0;
}
