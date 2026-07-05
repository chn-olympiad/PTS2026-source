#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;
//bool st;
ll qpow(ll x,ll y){
	if(!y)return 1;
	ll t=qpow(x,y/2);t=t*t%mod;
	if(y&1)t=t*x%mod;
	return t;
}
ll inv[5005];
int n,mx[5005],siz[5005];
ll tot,ans,tmp;
int dp[5005][5005];
int pre[5005][5005],suf[5005][5005];
int Pre[5005],Suf[5005],temp[5005];
vector<int>g[5005],h[5005];
void dfs(int x,int fa){
	mx[x]=siz[x]=1;
	for(auto u:g[x])
		if(u!=fa)h[x].push_back(u);
	if(!h[x].size()){
		dp[x][1]=1;
		tot++;
		mx[x]=1;
		return;
	}
	int pr=0;
	for(int i=0;i<h[x].size();i++){
		int u=h[x][i];
		dfs(u,x);
		Pre[u]=Pre[pr]+mx[u];
		for(int j=0;j<=Pre[pr];++j)
			for(int k=0;k<=mx[u];++k)pre[u][j+k]=(pre[u][j+k]+pre[pr][j]*1ll*dp[u][k])%mod;
		mx[x]=max(mx[x],mx[u]+1);
		siz[x]+=siz[u];
		pr=u;
	}
	pr=0;
	for(int i=h[x].size()-1;i>=0;i--){
		int u=h[x][i];
		Suf[u]=Suf[pr]+mx[u];
		for(int j=0;j<=Suf[pr];++j)
			for(int k=0;k<=mx[u];++k)suf[u][j+k]=(suf[u][j+k]+suf[pr][j]*1ll*dp[u][k])%mod;
		pr=u;
	}
	for(int i=0;i<h[x].size();i++){
		for(int j=0;j<=siz[x];j++)temp[j]=0;
		int u=h[x][i];
		int a=(i==0?0:h[x][i-1]),b=(i==((int)h[x].size()-1)?0:h[x][i+1]);
		for(int j=0;j<=Pre[a];j++)
			for(int k=0;k<=Suf[b];k++)temp[j+k]=(temp[j+k]+pre[a][j]*1ll*suf[b][k])%mod;
		if(a==0&&b==0)temp[0]=1;
		for(int j=0;j<=Pre[a]+Suf[b];j++)
			for(int k=0;k<=mx[u];k++){
				tmp=(1ll*temp[j]*dp[u][k]%mod*k%mod*inv[j+k])%mod;
				dp[x][k+1]=(dp[x][k+1]+tmp)%mod;
				ans=(ans+tmp*siz[u])%mod;
			}
	}
	if(x!=1)tot=(tot+siz[x])%mod;
}
void solve(){
	pre[0][0]=suf[0][0]=1;
	cin>>n;
	for(int i=1;i<=n;i++)inv[i]=qpow(i,mod-2);
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		g[u].push_back(v),g[v].push_back(u);
	}
	dfs(1,0);
	cout<<(tot-ans+mod)%mod<<'\n';
	for(int i=0;i<=n;i++)
		for(int j=0;j<=n;j++)pre[i][j]=suf[i][j]=dp[i][j]=0;
	for(int i=0;i<=n;i++)g[i].clear(),h[i].clear();tot=ans=0;
}
//bool ed;
int main(){
//	cout<<(&st-&ed)/1048576.0<<"MB";
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T;cin>>T>>T;while(T--)solve();
	return 0;
}
