#include<bits/stdc++.h>
using namespace std;
const int MAXN=5005,MOD=998244353;
int n,b[MAXN],iv[MAXN],f[MAXN][MAXN],d[MAXN],ans,sz[MAXN],g[MAXN][MAXN],h[MAXN],c[MAXN];
vector <int> G[MAXN];
void dfs(int u,int fz) {
	sz[u]=1,d[u]=0;
	if(fz) G[u].erase(find(G[u].begin(),G[u].end(),fz));
	if(G[u].empty()) return d[u]=1,f[u][1]=1,void();
	for(int v:G[u]) dfs(v,u),d[u]=max(d[u],d[v]+1),sz[u]+=sz[v];
	int m=0;
	for(int v:G[u]) b[++m]=v;
	memset(g[0],0,sizeof(g[0])),g[0][0]=1,c[0]=0;
	for(int i=1;i<=m;++i) {
		memset(g[i],0,sizeof(g[i])),c[i]=c[i-1]+d[b[i]];
		for(int x=i-1;x<=c[i-1];++x) for(int y=1;y<=d[b[i]];++y) {
			g[i][x+y]=(g[i][x+y]+1ll*g[i-1][x]*f[b[i]][y])%MOD;
		}
	}
	for(int i=1;i<=c[m];++i) g[m][i]=iv[i];
	for(int i=m;i>=1;--i) {
		memset(h,0,sizeof(h));
		for(int x=i-1;x<=c[i-1];++x) for(int y=1;y<=d[b[i]];++y) {
			int z=1ll*g[i][x+y]*f[b[i]][y]%MOD;
			h[x]=(h[x]+z)%MOD,z=1ll*z*y%MOD*g[i-1][x]%MOD;
			f[u][y+1]=(f[u][y+1]+z)%MOD;
			ans=(ans+1ll*z*(sz[u]-sz[b[i]]-1))%MOD;
		}
		memcpy(g[i-1],h,sizeof(g[i-1]));
	}
}
void solve() {
	cin>>n,memset(f,0,sizeof(f)),ans=0;
	for(int i=1;i<=n;++i) G[i].clear();
	for(int i=1,u,v;i<n;++i) cin>>u>>v,G[u].push_back(v),G[v].push_back(u);
	dfs(1,0);
	cout<<ans<<"\n";
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	iv[1]=1;
	for(int i=2;i<MAXN;++i) iv[i]=1ll*iv[MOD%i]*(MOD-MOD/i)%MOD;
	int ty,_; cin>>ty>>_;
	while(_--) solve();
	return 0;
}
