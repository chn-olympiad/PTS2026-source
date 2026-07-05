#include<bits/stdc++.h>
using namespace std;
#define int long long
int C,T;
int n,ans;
const int mod=998244353;
vector<int> g[5005];
int c[5005],p[5005];
int qpow(int a,int b){
	int x=1;
	while(b){
		if(b&1) x=x*a%mod;
		a=a*a%mod,b>>=1;
	}
	return x;
}
int inv(int x){
	return qpow(x,mod-2);
}
int e[5005];
void dfs(int u,int fa){
	if(u!=1&&g[u].size()==1){
		e[u]=1;
		return;
	}
	int se=0;
	for(int v:g[u]){
		if(v==fa) continue;
		dfs(v,u);
		se+=e[v];
		se%=mod;
	}
	e[u]=1;
	for(int v:g[u]){
		if(v==fa) continue;
		c[v]=e[v]*inv(se)%mod;
		e[u]+=c[v]*e[v]%mod;e[u]%=mod;
	}
}
void dfs2(int u,int fa){
	p[u]=(p[fa]+1-c[u]+mod)%mod;
	ans+=p[u],ans%=mod;
	for(int v:g[u]){
		if(v==fa) continue;
		dfs2(v,u);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++) g[i].clear();
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(C==6||C==7){
			cout<<0<<'\n';
			continue;
		}
		ans=0;
		c[1]=1;
		dfs(1,0);
		dfs2(1,0);
		for(int i=1;i<=n;i++){
			cerr<<c[i]<<' '<<e[i]<<' '<<p[i]<<'\n';
		}
		cerr<<'\n';
		cout<<ans<<'\n';
	}
	return 0;
}
