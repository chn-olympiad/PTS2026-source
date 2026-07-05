#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define test(x) cerr << "Test: " << (x) << '\n'
const int N = 1e5 + 19;
int f[N][20], deg[N], n, dep[N], dfn[N], rnk[N], cnt;
vector<int> G[N], g[N];
void dfs(int u,int fa) {
	f[u][0]=fa; dep[u]=dep[fa]+1;
	for (int i=1;i<20;++i) f[u][i]=f[f[u][i-1]][i-1];
	for (int v:G[u]) if (v^fa) dfs(v,u);
}
int LCA(int u,int v) {
	if (dep[u]>dep[v]) swap(u,v);
	for (int s=dep[v]-dep[u],i=0;i<20;++i) if (s>>i&1) v=f[v][i];
		if (u==v) return u;
	for (int i=19;~i;--i) if (f[u][i]!=f[v][i]) u=f[u][i],v=f[v][i];
	return f[u][0];
}
int dist(int u,int v) {
	return dep[u]+dep[v]-2*dep[LCA(u,v)];
}
int chk(int x,int y) {
	int p=g[x].size(),q=g[y].size();
	if (p==0 && q==0) return -1;
	if (p==0) return 0;
	if (q==0) return 1;
	for (int i=0;i<min(p,q);++i) {
		int res=chk(g[x][i],g[y][i]);
		// test(x);
		if (res!=-1) return res;
	} return p==q?-1:p>q;
}
bool cmp(int x,int y) {
	return chk(x,y)==1;
}
void init(int u,int fa) {
	g[u].clear();
	rnk[dfn[u]=++cnt]=u;
	for (int v:G[u]) if (v^fa) init(v,u);
	for (int i=dfn[u]+1;i<=cnt;++i) g[u].push_back(rnk[i]);
	sort(g[u].begin(),g[u].end(),cmp);
}
signed main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c; scanf("%d%d",&c,&n);
	for (int i=1,u,v;i<n;++i) {
		scanf("%d%d",&u,&v);
		G[u].push_back(v); G[v].push_back(u);
		++deg[u]; ++deg[v];
	}
	dfs(1,0);
	int q; scanf("%d",&q);
	while (q--) {
		int s,t,x,y,r; scanf("%d%d%d%d%d",&s,&t,&x,&y,&r);
		if (r==1) {
			int dis=dist(s,t);
			int A=deg[s]==1,B=deg[t]==1;
			int ans=0;
			if (x==0 && y==0) ans=0;
			else if (x==1 && y==0) ans=1;
			else if (x==0 && y==1) ans=1;
			else ans=dis+1;
			printf("%d\n",ans);
		} else {
			cnt=0; init(s,0); // test(chk(1,2)); test(g[1][0]);
			for (int i=1;i<=n;++i) r-=(chk(i,t)==1);
			printf("%d\n",r>=1);
		}
	}
	return 0;
}