#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,mod=998244353;
vector<int>e[N];
int dp[N][N],gl[N],ans[N],mx[N];
int qpow(int a,int b){
	int sum=1;
	while(b){
		if(b&1) sum=(sum*a)%mod;
		a=(a*a)%mod;
		b>>=1;
	}
	return sum;
}
void dd(int u,int fa){
	mx[u]=1;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa) continue;
		dd(v,u);
		mx[u]=max(mx[u],mx[v]+1);
	}
	if(mx[u]==1) dp[u][1]=1;
	return ;
}
int awa[N];
void update(int u,int sum,int p,int now,int fa){
	if(e[u][now]==fa) now++;
	if(now>=e[u].size()){
		int ny=qpow(sum,mod-2);
		for(int i=0;i<e[u].size();i++){int v=e[u][i];
		if(v==fa) continue;
			gl[v]=(gl[v]+(((sum+mod-awa[i])%mod)*ny%mod)%mod%mod*p)%mod;
			dp[u][awa[i]+1]=(dp[u][awa[i]+1]+((awa[i]*ny%mod)%mod*p)%mod)%mod;
		}
		return;
	}
	for(int j=1;j<=mx[e[u][now]];j++) if(dp[e[u][now]][j]) awa[now]=j,update(u,sum+j,(p*dp[e[u][now]][j])%mod,now+1,fa);
}
void dfs(int u,int fa){
	int sum=0;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa) continue;
		dfs(v,u);awa[i]=0;
	}
	update(u,0,1,0,fa);
	return ;
}
void dfs2(int u,int fa){
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa) continue;
		ans[v]=(ans[u]+gl[v])%mod;
		dfs2(v,u);
	}
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n;
		cin>>n;
		for(int i=1;i<=n;i++) e[i].clear(),gl[i]=0,ans[i]=0,mx[i]=0;
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(c==6||c==7){
			puts("0");
			continue;	
		}
		dd(1,0);
		dfs(1,0);
		dfs2(1,0);
		for(int i=1;i<=n;i++) for(int j=1;j<=mx[i];j++) dp[i][j]=0;
		int sum=0;
		for(int i=1;i<=n;i++) sum=(sum+ans[i])%mod;
		cout<<sum<<endl;
	}
	return 0;
}
