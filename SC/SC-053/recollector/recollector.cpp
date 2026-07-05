#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005,mod=998244353;
int dp[N][N],p[N],dep[N],sz[N];
//dp u,i 
vector<int>G[N];
int n;
void add(int &x,int y){
    (x+=y)%=mod;
}
int fpow(int s,int t){
    int ans=1,res=s;
    while(t){
        if(t&1)ans=ans*res%mod;
        res=res*res%mod,t>>=1;
    }
    return ans;
}
int fac[N],ifac[N],inv[N];
int ans;
vector<int>res;
void slove(int u,int l,int r,int sum,vector<int>P){
    if(l==r){
        int v=res[l];
        for(int i=1;i<=dep[v];i++)for(int j=0;j<=sz[u]-dep[v];j++){
            int tmp=dp[v][i]*i%mod*P[j]%mod*inv[i+j];
            add(dp[u][i+1],tmp);
            add(p[v],tmp);
        }
        return;
    }
    int mid=(l+r>>1);
    vector<int>tP=P;
    int tsum=sum;
    for(int i=l;i<=mid;i++){
        int x=res[i];
        vector<int>nP(tsum+dep[x]+1,0);
        for(int i=0;i<=tsum;i++)for(int j=1;j<=dep[x];j++){
            add(nP[i+j],P[i]*dp[x][j]);
        }
        tsum+=dep[x];
        P.swap(nP);
    }
    slove(u,mid+1,r,tsum,P);
    P=tP,tsum=sum;
    for(int i=mid+1;i<=r;i++){
        int x=res[i];
        vector<int>nP(tsum+dep[x]+1,0);
        for(int i=0;i<=tsum;i++)for(int j=1;j<=dep[x];j++){
            add(nP[i+j],P[i]*dp[x][j]);
        }
        tsum+=dep[x];
        P.swap(nP);
    }
    slove(u,l,mid,tsum,P);
}
void dfs(int u,int fa){
    dep[u]=1,sz[u]=0;
    if(G[u].size()==1&&G[u][0]==fa){
        return dp[u][1]=1,void();
    }
    for(auto v:G[u]){
        if(v==fa)continue;
        dfs(v,u);
        dep[u]=max(dep[u],dep[v]+1);
        sz[u]+=dep[v];
    }
    res.clear();
    res.push_back(0);
    for(auto v:G[u])if(v!=fa){
        res.push_back(v);
    }
    slove(u,1,res.size()-1,0,{1});
}
void work(int u,int fa,int now){
    add(ans,now);
    for(auto v:G[u]){
        if(v==fa)continue;
        work(v,u,(now+mod+1-p[v])%mod);
    }
}
void solve(){
    memset(dp,0,sizeof(dp));
    memset(p,0,sizeof(p));
    cin>>n;
    if(n==1){
        return cout<<0<<'\n',void();
    }
    for(int i=1;i<=n;i++)G[i].clear();
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        G[u].push_back(v),G[v].push_back(u);
    }
    dfs(1,0);
    ans=0;
    work(1,0,0);
    cout<<ans<<'\n';
}
void init(){
	fac[0]=1;
	int n=5000;
	for(int i=1;i<=n;i++)fac[i]=fac[i-1]*i%mod;
	ifac[n]=fpow(fac[n],mod-2);
	for(int i=n-1;i>=1;i--)ifac[i]=ifac[i+1]*(i+1)%mod;
	for(int i=1;i<=n;i++)inv[i]=ifac[i]*fac[i-1]%mod;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    init();
    int c,T;cin>>c>>T;
    while(T--)solve();
    return 0;
}
/*
0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12

*/