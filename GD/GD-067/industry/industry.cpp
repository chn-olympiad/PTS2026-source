#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=3e5+10;
int tc,n;
vector<int> g[N];
namespace n1e5_q00{
	bool check(){
		return tc>=3&&tc<=11;
	}
	int fa[N],dfn[N],ed[N],dfcnt;
	vector<int> sub[N],rsub[N];
	int deg[N];
	void make_sub(int u,int v){
		sub[u].push_back(v);
		rsub[v].push_back(u);
		deg[u]++;
	}
	void dfs1(int u){
		dfn[u]=++dfcnt;
		for(int v:g[u]) if(v!=fa[u]) make_sub(u,v);
		for(int v:g[u]) if(v!=fa[u]) {
			fa[v]=u; dfs1(v);
			for(int w:g[u]) if(w!=fa[u]&&w!=v) make_sub(n+v,w);
			if(u!=1) make_sub(n+v,n+u);
		}
		for(int v:g[u]) if(v!=fa[u]) make_sub(2*n+u,v);
		if(u!=1) make_sub(2*n+u,n+u);
		ed[u]=dfcnt;
	}
	int rk[N],ord[N],oc;
	int cmp(int u,int v){
		if(rk[u]&&rk[v]) return rk[u]-rk[v];
		for(int i=0;i<sub[u].size()&&i<sub[v].size();i++) {
			int x=cmp(sub[u][i],sub[v][i]);
			if(x) return x;
		}
		if(sub[u].size()>sub[v].size()) return 1;
		else if(sub[u].size()==sub[v].size()) return 0;
		else return -1;
	}
	struct cmp_gt{ bool operator()(int u,int v)const{ return cmp(u,v)>0; } };
	int m;
	vector<array<int,3>> off[N];
	int ans[N];
	struct BIT{
		int t[N];
		void c(int x,int d){ for(;x;x&=x-1) t[x]+=d; }
		int q(int x){ int ans=0; for(;x<N;x+=x&-x) ans+=t[x]; return ans; }
	}T;
	int ch[N];
	void dfs2(int u){
		for(auto [y,r,id]:off[u]) {
			int val;
			if(y==u) val=2*n+u;
			else if(!ch[y]) val=y;
			else val=n+ch[y];
			val=rk[val];
			// printf("query %d: %d\n",id,1+T.q(val+1));
			// for(int i=4;i>=1;i--) printf("%d ",T.q(i)); puts("");
			ans[id]=(1+T.q(val+1)<=r);
		}
		for(int v:g[u]) if(v!=fa[u]){
			T.c(rk[2*n+u],-1);
			T.c(rk[2*n+v],1);
			T.c(rk[n+v],1);
			T.c(rk[v],-1);
			ch[u]=v;
			dfs2(v);
			ch[u]=0;
			T.c(rk[2*n+u],1);
			T.c(rk[2*n+v],-1);
			T.c(rk[n+v],-1);
			T.c(rk[v],1);
		}
	}
	void solve(){
		dfs1(1);
		priority_queue<int,vector<int>,cmp_gt> q;
		for(int i=1;i<=3*n;i++) if(!deg[i]) q.push(i);
		// for(int i=1;i<=3*n;i++) {
		// 	printf("%d: ",i);
		// 	for(int v:sub[i]) printf("%d ",v); puts("");
		// }
		while(!q.empty()){
			int u=q.top(); q.pop();
			if(oc&&cmp(ord[oc],u)==0) rk[u]=rk[ord[oc]];
			else rk[u]=rk[ord[oc]]+1;
			ord[++oc]=u;
			for(int v:rsub[u]) if(!--deg[v]) {
				sort(sub[v].begin(),sub[v].end(),cmp_gt());
				q.push(v);
			}
		}
		// for(int i=1;i<=oc;i++) printf("%d ",ord[i]); puts("");
		// for(int i=1;i<=oc;i++) printf("%d ",rk[ord[i]]); puts("");
		scanf("%d",&m);
		for(int i=1;i<=m;i++){
			int x,y,r;
			scanf("%d%d%*d%*d%d",&x,&y,&r);
			off[x].push_back({y,r,i});
		}
		for(int i=2;i<=n;i++) T.c(rk[i],1);
		T.c(rk[2*n+1],1);
		dfs2(1);
		for(int i=1;i<=m;i++){
			printf("%d\n",ans[i]);
		}
	}
}; // 3-11
namespace ris1{
	bool check(){ return tc==2; }
	int dep[N],up[N][21];
	void dfs(int u,int fa){
		up[u][0]=fa; dep[u]=dep[fa]+1;
		for(int i=1;i<=20;i++) up[u][i]=up[up[u][i-1]][i-1];
		for(int v:g[u]) if(v!=fa) dfs(v,u);
	}
	int lca(int u,int v){
		if(dep[u]<dep[v]) swap(u,v);
		for(int i=20;i>=0;i--) if(dep[up[u][i]]>=dep[v]) u=up[u][i];
		if(u==v) return u;
		for(int i=20;i>=0;i--) if(up[u][i]!=up[v][i]) u=up[u][i],v=up[v][i];
		return up[u][0];
	}
	int dist(int u,int v){ return dep[u]+dep[v]-2*dep[lca(u,v)]; }
	void solve(){
		dfs(1,1);
		int m;
		scanf("%d",&m);
		while(m--){
			int s,t,ox,oy;
			scanf("%d%d%d%d%*d",&s,&t,&ox,&oy);
			if(ox+oy==0){
				puts(s==t?"1":"0");
			}else if(ox+oy==1){
				puts("1");
			}else{
				printf("%d\n",dist(s,t)+1);
			}
		}
	}
};
namespace juhua{
	bool check(){ return tc==1; }
	int rt;
	vector<int> path(int u,int v){
		if(u==rt&&v==rt) return {rt};
		else if(u==rt||v==rt) return {u,v};
		else return {u,v,rt};
	}
	int rnk(int x,int y){
		if(x==rt){
			if(y==rt) return 1;
			else return 2;
		}else {
			if(y==x) return 1;
			else if(y==rt) return 2;
			else return 3;
		}
	}
	void solve(){
		rt=1; while(g[rt].size()!=n-1) rt++;
		int m;
		scanf("%d",&m);
		while(m--){
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			vector<int> x,y;
			if(ox==0) x={s};
			else x=path(s,t);
			if(oy==0) y={t};
			else y=path(s,t);
			int ans=0;
			for(int u:x) for(int v:y) if(rnk(u,v)<=r) ++ans;
			printf("%d\n",ans);
		}
	}
};
int main(){
#ifndef LCH
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
#endif
	scanf("%d%d",&tc,&n);
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(juhua::check()) return juhua::solve(),0;
	if(ris1::check()) return ris1::solve(),0;
	if(n1e5_q00::check()) return n1e5_q00::solve(),0;
}