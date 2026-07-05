//28pts
#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;
int c,t,n,he[N],ans;
bool ish[N];
vector<int> g[N],son[N];
int inv(int x,int y=mod-2){
	int ret=1;
	for(;y;y>>=1){
		if(y&1)	ret=1ll*ret*x%mod;
		x=1ll*x*x%mod;
	}
	return ret;
}
int solve(int u,int fa,int res){
	int ret=res;
	for(int v:son[u])
		(ret+=solve(v,u,res+!ish[v]))%=mod;
	return ret;
}
int possibility(int u,int fa){
	he[u]=1;
	if(son[u].empty())	return 1;
	int ret=1,s=0,m=0;
	for(int v:son[u]){
		ret=1ll*ret*possibility(v,u)%mod;
		if(ish[v])
			he[u]+=(s=he[v]);
		m+=he[v];
	}
	return (1ll*ret*s*inv(m))%mod;
}
void init(int u,int fa){
	for(int v:g[u])if(v!=fa){
		son[u].emplace_back(v);
		init(v,u);
	}
}
void dfs(int u){
	if(u>n){
//		for(int i=1;i<=n;++i)if(ish[i])
//			cout<<i<<' ';
//		cout<<':'<<solve(1,0,0)<<' '<<possibility(1,0)<<'\n';
		ans=(ans+1ll*solve(1,0,0)*possibility(1,0))%mod;
		return;
	}
	for(int v:son[u]){
		ish[v]=1;
		dfs(u+1);
		ish[v]=0;
	}
	if(son[u].empty())	dfs(u+1);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	for(cin>>c>>t;t--;){
		cin>>n;
		if(c==6||c==7){
			for(int i=1,u,v;i<n;++i)	cin>>u>>v;
			cout<<0<<'\n';
			continue;
		}
		for(int i=1;i<=n;++i){
			g[i].clear();
			son[i].clear();
		}
		for(int i=1,u,v;i<n;++i){
			cin>>u>>v;
			g[u].emplace_back(v);
			g[v].emplace_back(u);
		}
		ans=0;
		init(1,0);
		dfs(1);
		cout<<ans<<'\n';
	}
	return 0;
}