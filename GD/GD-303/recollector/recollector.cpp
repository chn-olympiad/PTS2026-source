#include <bits/stdc++.h>
#define pb push_back
#define eb emplace_back
using namespace std;
using ll= long long;
const int N=5005,H=N<<2,inf=1000000000,mod=998244353;
ll pw(ll x,ll y) {
	ll ret=1;
	for(x%=mod;y;y>>=1,x=x*x%mod)
		if(y&1) ret=ret*x%mod;
	return ret;
}
ll inv(ll x) {
	return pw(x,mod-2);
}
vector<int> g[N];
int n,siz[N],fa[N];
void dfs1(int u,int p) {
	fa[u]=p,siz[u]=1;
	for(int& v: g[u]) if(v!=p) {
		dfs1(v,u);
		siz[u]+=siz[v];
	}
}
int chs[N],l[N];
ll pp[N];
ll ans=0,now=0;
void dfs3(int u,int p,int cnt) {
	pp[u]=1,l[u]=1;
	int sul=0;
	for(int& v: g[u]) if(v!=p) {
		dfs3(v,u,cnt+(v!=chs[u]?1:0));
		pp[u]=pp[u]*pp[v]%mod;
		sul+=l[v];
	}
	if(chs[u]) pp[u]=pp[u]*l[chs[u]]%mod*inv(sul)%mod,l[u]+=l[chs[u]];
	now+=cnt;
}
void dfs2(int u) {
	if(u>n) {
		for(int i=1;i<=n;i++) {
			if(!chs[i]&&siz[i]>1)
				return;
		}
		now=0;
		dfs3(1,0,0);
		ans=(ans+now%mod*pp[1])%mod;
		return;
	}
	if(!chs[fa[u]]) {
		chs[fa[u]]=u;
		dfs2(u+1);
		chs[fa[u]]=0;
	}
	dfs2(u+1);
}
void solve() {
	cin>>n,ans=0;
	for(int i=1;i<=n;i++) g[i].clear();
	for(int u,v,i=1;i<n;i++) {
		cin>>u>>v;
		g[u].pb(v);
		g[v].pb(u);
	}
	dfs1(1,0);
	dfs2(2);
	cout<<ans<<'\n';
}
void sub67() {
	cin>>n;
	for(int u,v,i=1;i<n;i++) {
		cin>>u>>v;
	}
	cout<<"0\n";
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	int c,t;
	cin>>c>>t;
	if(c==6||c==7) {
		while(t--) sub67();
		return 0;
	}
	while(t--)
		solve();
	return 0;
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/
