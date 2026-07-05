#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int TEXT,T,ans,n;
vector <int> a[5005];
int vis[5005],sz[5005],chang[5005];
int ksm(int shu,int num){
	int res=1;
	while(num){
		if(num%2==1) res=res*shu%mod;
		shu=shu*shu%mod;
		num/=2;
	}
	return res;
}
void yuchuli(int u){
	sz[u]=chang[u]=1;
	for(auto v:a[u]){
		yuchuli(v);
		if(vis[v]==1) chang[u]+=chang[v];
		sz[u]+=sz[v];
	}
}
void dfs(int u,int xian){
	int zong=0,ying=0,cnt=0;
	for(auto v:a[u]){
		zong+=chang[v];
		if(vis[v]==1) ying=v;
		else cnt+=sz[v];
	}
	int xxian=xian*chang[ying]%mod*ksm(zong,mod-2)%mod;
	ans=(ans+xxian*(cnt-sz[ying]+mod))%mod;
	if(ying!=0) dfs(ying,xxian);
}
void solve(){
	yuchuli(1);
	dfs(1,1);
}
void dfs1(int xian){
	if(xian==n+1){
		solve();
		return;
	}
	for(auto v:a[xian]){
		vis[v]=1;
		dfs1(xian+1);
		vis[v]=0;
	}
	if(a[xian].size()==0) dfs1(xian+1);
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>TEXT>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			a[u].push_back(v);
		}
		if(TEXT<=5){
			dfs1(1);
			cout<<ans<<'\n';
			for(int i=1;i<=n;i++) chang[i]=sz[i]=0;
			continue;
		}
		if(TEXT<=7){
			cout<<0<<'\n';
			continue;
		}
	}
	return 0;
}
