#include<bits/stdc++.h>
using namespace std;
const int N=1e5+7;
int fa[N],dep[N],sz[N],son[N],tp[N],id,n,q;
vector<int> g[N];
void dfs1(int u,int pa){
	fa[u]=pa,dep[u]=dep[pa]+1,sz[u]=1;
	for (auto v:g[u]){
		if (v==pa) continue;
		dfs1(v,u),sz[u]+=sz[v];
		if (sz[v]>sz[son[u]]) son[u]=v;
	}
}
void dfs2(int u,int anc){
	tp[u]=anc;
	if (son[u]) dfs2(son[u],anc);
	for (auto v:g[u])
		if (v!=fa[u] && v!=son[u]) dfs2(v,v);
}
int lca(int u,int v){
	while (tp[u]!=tp[v]){
		if (dep[tp[u]]<dep[tp[v]]) swap(u,v);
		u=fa[tp[u]];
	}
	if (dep[u]<dep[v]) return u;
	return v;
}
int dis(int u,int v){
	return dep[u]+dep[v]-2*dep[lca(u,v)]+1;
}
namespace sub1{
	int rt,a[7],b[7];
	int calc(int x,int y){
		if (x==y) return 1;
		if (x==rt) return 2;
		return y==rt ? 2 : 3;
	}
	void solve(){
		for (int i=1;i<=n;++i)
			if ((int)g[i].size()==n-1) rt=i;
		while (q--){
			int x,y,ox,oy,r,na=0,nb=0;
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
			if (!ox || x==y) a[++na]=x;
			else{
				a[++na]=x,a[++na]=y;
				if (x!=rt && y!=rt) a[++na]=rt;
			}
			if (!oy || x==y) b[++nb]=y;
			else{
				b[++nb]=x,b[++nb]=y;
				if (x!=rt && y!=rt) b[++nb]=rt;
			}
			int ans=0;
			for (int i=1;i<=na;++i)
				for (int j=1;j<=nb;++j)
					ans+=(calc(a[i],b[j])<=r);
			printf("%d\n",ans);
		}
		exit(0);
	}
}
namespace sub2{
	void solve(){
		while (q--){
			int x,y,ox,oy,r;
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
			if (!ox && !oy) printf("%d\n",(x==y));
			else if (ox && oy) printf("%d\n",dis(x,y));
			else puts("1");
		}
		exit(0);
	}
}
namespace sub4{
	const int M=2007;
	using vi=vector<int>;
	int a[M][M],fa[M];
	vi vc[M];
	void dfs(int u,int pa){
		vc[u].clear(),fa[u]=pa;
		for (auto v:g[u]){
			if (v==pa) continue;
			dfs(v,u),vc[u].push_back(v);
			for (auto i:vc[v]) vc[u].push_back(i);
		}
	}
	bool cmp2(int x,int y);
	int cmp(int x,int y){
		sort(vc[x].begin(),vc[x].end(),cmp2);
		sort(vc[y].begin(),vc[y].end(),cmp2);
		int sx=vc[x].size(),sy=vc[y].size();
		for (int i=0;i<sx && i<sy;++i){
			int c=cmp(vc[x][i],vc[y][i]);
			if (c) return c;
		}
		if (sx<sy) return -1;
		if (sx>sy) return 1;
		return 0;
	}
	bool cmp2(int x,int y){
		return cmp(x,y)==1;
	}
	void solve(){
		for (int i=1;i<=n;++i){
			dfs(i,0),sort(vc[i].begin(),vc[i].end(),cmp2);
			a[i][i]=1;
			for (int j=0;j<n;++j){
				if (j && !cmp(vc[i][j-1],vc[i][j])) a[i][vc[i][j]]=a[i][vc[i][j-1]];
				else a[i][vc[i][j]]=j+2;
			}
		}
		while (q--){
			int x,y,ox,oy,r;
			scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
			printf("%d\n",(a[x][y]<=r));
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&id,&n);
	for (int i=1,u,v;i<n;++i){
		scanf("%d%d",&u,&v);
		g[u].push_back(v),g[v].push_back(u);
	}
	dfs1(1,0),dfs2(1,1);
	scanf("%d",&q);
	if (id==1) sub1::solve();
	if (id==2) sub2::solve();
	sub4::solve();
	return 0;
}