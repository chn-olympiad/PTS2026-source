#include <bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,m,dep[N],deg[N];
int fa[N],sz[N],son[N],top[N];
vector<int> g[N];
struct Qry{
	int s,t,ox,oy;
	int r;
}q[N];
void solve1(){
	int rt=0;
	for(int i=1;i<=n;++i){
		if(deg[i]!=1){
			rt=i;
			break;
		}
	}
	for(int i=1;i<=m;++i){
		if(q[i].s==q[i].t){
			cout<<"1\n";
			continue;
		}
		int r=q[i].r;
		if(q[i].s!=rt && q[i].t!=rt){
			if(q[i].ox==0 && q[i].oy==0){
				if(r>=3) cout<<"1\n";
				else cout<<"0\n";
				continue;
			}
			else if(q[i].ox==0 || q[i].oy==0){
				if(r==1) cout<<"1\n";
				else if(r==2) cout<<"2\n";
				else cout<<"3\n";
				continue;
			}
			else{
				if(r==1) cout<<"3\n";
				else if(r==2) cout<<"7\n";
				else cout<<"9\n";
				continue;
			}
		}
		else if(q[i].s==rt || q[i].t==rt){
			if(q[i].ox==0 && q[i].oy==0){
				if(r>=2) cout<<"1\n";
				else cout<<"0\n";
				continue;
			}
			else if(q[i].ox==0 || q[i].oy==0){
				if(r==1) cout<<"1\n";
				else cout<<"2\n";
				continue;
			}
			else{
				if(q[i].r==1) cout<<"2\n";
				else cout<<"4\n";
				continue;
			}
		}
	}
}
void dfs1(int u,int p){
	dep[u]=dep[p]+1;
	fa[u]=p;
	sz[u]=1;
	son[u]=-1;
	for(int v : g[u]){
		if(v==p) continue;
		dfs1(v,u);
		sz[u]+=sz[v];
		if(son[u]==-1 || sz[v]>sz[son[u]]) 
			son[u]=v;
	}
}
void dfs2(int u,int t){
	top[u]=t;
	if(son[u]!=-1) dfs2(son[u],t);
	for(int v : g[u]){
		if(v==fa[u] || v==son[u]) continue;
		dfs2(v,v);
	}
}
int LCA(int x,int y){
	while(top[x]!=top[y]){
		if(dep[top[x]]<dep[top[y]]) swap(x,y);
		x=fa[top[x]];
	}
	return dep[x]<dep[y]?x:y;
}
vector<int> ord;
void dfs(int u,int p){
	dep[u]=dep[p]+1;
	for(int v : g[u]){
		if(v==p) continue;
		dfs(v,u);
		ord.push_back(v);
	}
}
void solve2(){
	dfs1(1,0);
	dfs2(1,0);
	for(int i=1;i<=m;++i){
		int x=q[i].s,y=q[i].t;
		int lca=LCA(x,y);
		if(q[i].ox==0 && q[i].oy==0){
			if(q[i].s==q[i].t) cout<<"1\n";
			else cout<<"0\n";
		}
		else if(q[i].ox+q[i].oy==1) cout<<"1\n";
		else cout<<dep[x]+dep[y]-2*dep[lca]+1<<"\n";
	}
}
void solve3(){
	for(int i=1;i<=m;++i){
		dfs(q[i].s,0);
//		int pos=0;
//		for(int i=0;i<ord.size();++i){
//			if(i==q[i].t) pos=i;
//		}
//		if(ord.size()-pos<=q[i].r) cout<<"1\n";
//		else cout<<"0\n";
		if(dep[q[i].t]<=q[i].r) cout<<"1\n";
		else cout<<"0\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int c;
	cin>>c;
	cin>>n;
	for(int i=1,u,v;i<n;++i){
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
		deg[u]++,deg[v]++;
	}
	cin>>m;
	for(int i=1;i<=m;++i) cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
	if(c==1){
		solve1();
		return 0;
	}
	if(c==2){
		solve2();
		return 0;
	}
	if(c==5 || c==6 || c==7 || c==8){
		solve3();
		return 0;
	}
	return 0;
}

