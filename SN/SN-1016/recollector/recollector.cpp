//SN-1016  西安铁一中学 王圣凯 
#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int long long
const int N=2e5+5,mod=998244353;
int pw(int x,int t){
	int a=x,ret=1;
	while(t){
		if(t&1)ret=(ret*a)%mod;
		a=a*a%mod;
		t>>=1;
	}
	return ret;
}
int n;
vector<int>g[N];
int dep[N],dp[N],mxdep,siz[N];
void init(int x,int fa){
	siz[x]=1;
	dep[x]=1;
	for(int y:g[x]){
		if(y==fa)continue;
		init(y,x);
		dep[x]=max(dep[x],dep[y]+1);
		siz[x]+=siz[y];
	}
}
void dfs(int x,int fa){
	int sum=0,sn=0,num=0;
	for(int y:g[x]){
		if(y==fa)continue;
		dfs(y,x);
		sum+=dep[y];
		num=(num+dp[y])%mod;
		sn++;
	}
//	dp[x]=num*(sn-1)%mod;
	for(int y:g[x]){
		if(y==fa)continue;
		int s=dp[y];
		s=(s*dep[y])%mod;
		s=(s*pw(sum,mod-2)%mod)%mod;
		dp[x]=(dp[x]+s%mod)%mod;
		
		s=dp[y]+siz[y];
		s=(s*(sum-dep[y]))%mod;
		s=(s*pw(sum,mod-2)%mod)%mod;
		dp[x]=(dp[x]+s%mod)%mod;
		
	}
}
void sol(){
	cin>>n;
	for(int i=1;i<=n;i++)g[i].clear(),siz[i]=dep[i]=dp[i]=0;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
//	mxdep=0;
	init(1,0);
//	for(int i=1;i<=n;i++)dep[i]=mxdep-dep[i]+1;
	dfs(1,0);
	cout<<dp[1]%mod<<'\n';
//	for(int i=1;i<=n;i++)cout<<dp[i]<<' ';
//	cout<<"\n\n";
//	cout<<(49ll*pw(10,mod-2))%mod<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);
	int c,t;cin>>c>>t;
	while(t--)sol();
	return 0;
}
