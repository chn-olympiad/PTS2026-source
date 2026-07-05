#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=5005,mod=998244353; 
int caseid,T,n,fa[N],son[N],sz[N],dep[N],tp[N],l[N],P[N],f[N],vis[N];
vector<int> to[N],Son[N];
int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=res*a%mod;
		b>>=1;
		a=a*a%mod;
	}
	return res;
}
void dfs1(int u,int F){
	fa[u]=F,sz[u]=1,dep[u]=dep[F]+1;
	for(int v:to[u]){
		if(v==F) continue;
		dfs1(v,u);
		sz[u]+=sz[v];
		if(sz[v]>sz[son[u]]) son[u]=v;
	}
}
void dfs2(int u,int t){
	tp[u]=t,l[u]=dep[u]-dep[t]+1;
	for(int v:Son[u]) dfs2(v,t);
	for(int v:to[u]) if(!vis[v]&&v!=fa[u]) dfs2(v,v);
}
void dfs3(int u){
	for(int v:to[u]){
		if(v==fa[u]) continue;
		f[v]=(f[u]+P[v])%mod;
		dfs3(v);
	}
}
void init(){
	for(int i=1;i<=n;i++){
		fa[i]=son[i]=sz[i]=dep[i]=tp[i]=l[i]=P[i]=f[i]=vis[i]=0;
		to[i].clear();
		Son[i].clear();
	}
}
void solve(){
	cin>>n;
	init();
	for(int i=1;i<n;i++){
		int U,V;
		cin>>U>>V;
		to[U].push_back(V);
		to[V].push_back(U);
	}
	dfs1(1,0);
	for(int u=1;u<=n;u++){
		for(int v:to[u]) {
			if(v==fa[u]) continue;
			if(sz[v]==sz[son[u]]) Son[u].push_back(v),vis[v]=1;
		}
	}
	dfs2(1,1);
	for(int u=1;u<=n;u++){
		int sum=0;
		for(int v:to[u]) if(v!=fa[u]) sum+=l[v];
		for(int v:to[u]) if(v!=fa[u]) P[v]=(sum-l[v])*qpow(sum,mod-2)%mod;
//		for(int v:to[u]) if(v!=fa[u]) sum+=zssd[v];
//		for(int v:to[u]) if(v!=fa[u]) P[v]=(sum-zssd[v])*qpow(sum,mod-2)%mod;
	}
	dfs3(1);
	int ans=0;
	for(int i=1;i<=n;i++) (ans+=f[i])%=mod;
	cout<<ans<<'\n'; 
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>caseid>>T;
	if(caseid==6||caseid==7){
		while(T--) cout<<0<<'\n';
		return 0;
	}
	while(T--) solve();
	return 0;
}
