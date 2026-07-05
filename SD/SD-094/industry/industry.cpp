#include<bits/stdc++.h>
#define int long long
#define INF 0x3f3f3f3f3f3f3f3f
#define mkp(a,b) make_pair(a,b)
#define pii pair<int,int>
using namespace std;
int C;
namespace Subtask1{
	const int N=1e5+5;
	int n,m;
	struct Edge{
		int head[N],idx;
		struct edge{
			int nxt,to;
		}e[N<<1];
		void add(int u,int v){
			e[++idx]=(edge){head[u],v};
			head[u]=idx;
		}
	}G;
	int dep[N],Fa[N],son[N],bos[N],top[N];
	void dfs1(int u,int fa){
		Fa[u]=fa;bos[u]=1;
		for(int i=G.head[u];i;i=G.e[i].nxt){
			int v=G.e[i].to;
			if(v==fa) continue;
			dfs1(v,u);
			bos[u]+=bos[v];
			if(bos[v]>bos[son[u]]) son[u]=v;
		}
	}
	void dfs2(int u,int tp,int fa){
		dep[u]=dep[fa]+1;top[u]=tp;
		if(son[u]) dfs2(son[u],tp,u);
		for(int i=G.head[u];i;i=G.e[i].nxt){
			int v=G.e[i].to;
			if(v==fa||v==son[u]) continue;
			dfs2(v,v,u);
		}
	}
	int lca(int x,int y){
		while(top[x]!=top[y]){
			if(dep[top[x]]<dep[top[y]]) swap(x,y);
			x=Fa[top[x]];
		}
		return dep[x]<dep[y]?x:y;
	}
	int dis(int x,int y){return dep[x]+dep[y]-2*dep[lca(x,y)]+1;}
	void solve(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			G.add(u,v);G.add(v,u);
		}
		dfs1(1,0);dfs2(1,1,0);
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0){
				if(s==t) cout<<"1\n";
				else cout<<"0\n";
			}
			else if(ox==1&&oy==1){
				cout<<dis(s,t)<<'\n';
			}
			else cout<<1<<'\n';
		}
	}
};
namespace Subtask{
	const int N=1e5+5;
	int n,m;
	struct Edge{
		int head[N],idx;
		struct edge{
			int nxt,to;
		}e[N<<1];
		void add(int u,int v){
			e[++idx]=(edge){head[u],v};
			head[u]=idx;
		}
	}G;
	int Fa[N],bos[N],dep[N],f[N],gr[N];
	pii ft,sd;
	void dfs(int u,int fa){
		Fa[u]=fa;bos[u]=1;dep[u]=dep[fa]+1;
		f[u]=dep[u];
		for(int i=G.head[u];i;i=G.e[i].nxt){
			int v=G.e[i].to;
			if(v==fa) continue;
			if(u!=1) gr[v]=gr[u];
			dfs(v,u);
			f[u]=max(f[u],f[v]);
			bos[u]+=bos[v];
		}
	}
	void solve(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			G.add(u,v);G.add(v,u);
		}
		for(int i=G.head[1];i;i=G.e[i].nxt) gr[G.e[i].to]=G.e[i].to;
		dfs(1,0);
		for(int i=G.head[1];i;i=G.e[i].nxt){
			int v=G.e[i].to;
			if(f[v]>ft.first) sd=ft,ft=mkp(f[v],v);
			else if(f[v]>sd.first) sd=mkp(f[v],v);
		}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;int flag=0;
			for(int i=G.head[s];i;i=G.e[i].nxt){
				int v=G.e[i].to;
				if(v==t) flag=1;
			}
			if(!flag){cout<<0<<'\n';continue;}
			int Dm=0,vv=0,Bm=0;
			for(int i=G.head[s];i;i=G.e[i].nxt){
				int v=G.e[i].to;
				if(v==Fa[s]){
					int dp=0;
					if(gr[v]==ft.second) dp=dep[v]+sd.first;
					else dp=dep[v]+ft.first;
					if(dp>Dm){
						Dm=dp;
						vv=v;
						Bm=n-bos[s];
					}
					else if(dp==Dm){
						if(n-bos[s]>Bm) Bm=n-bos[s],vv=v;
					}
				}
				else{
					if(f[v]>Dm){
						Dm=f[v];
						vv=v;
						Bm=bos[v];
					}
					else if(Dm==f[v]&&bos[v]>Bm) Bm=bos[v],vv=v;
				}
			}
			if(vv==t) cout<<"1\n";
			else cout<<"0\n";
		}
	}
};
namespace Subtaskk{
	const int N=2000+5;
	int n,m;
	struct Edge{
		int head[N],idx;
		struct edge{
			int nxt,to;
		}e[N<<1];
		void add(int u,int v){
			e[++idx]=(edge){head[u],v};
			head[u]=idx;
		}
	}G;
	int bos[N],dep[N],f[N];
	int a[N][N],g[N][N],p[N][N];
	bool cmp(int x,int y){
		if(f[x]==f[y]) return bos[x]>bos[y];
		return f[x]>f[y];
	}
	void dfs(int u,int fa){
		bos[u]=1;dep[u]=dep[fa]+1;
		f[u]=dep[u];
		for(int i=G.head[u];i;i=G.e[i].nxt){
			int v=G.e[i].to;
			if(v==fa) continue;
			dfs(v,u);
			f[u]=max(f[u],f[v]);
			bos[u]+=bos[v];
		}
	}
	void solve(){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			G.add(u,v);G.add(v,u);
		}
		for(int s=1;s<=n;s++){
			iota(a[s]+1,a[s]+1+n,1);
			dfs(s,0);
			sort(a[s]+1,a[s]+1+n,cmp);
			for(int i=1;i<=n;i++) g[s][a[s][i]]=i;
			for(int i=1;i<=n;i++){
				if(f[a[s][i]]==f[a[s][i-1]]&&bos[a[s][i]]==bos[a[s][i-1]]) p[s][i]=p[s][i-1];
				else p[s][i]=p[s][i-1]+1;
			}
		}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			int v=p[s][g[s][t]];
			if(v<=r) cout<<"1\n";
			else cout<<"0\n";
		}
	}
};
signed main(){
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(false);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C;
	if(C==2) Subtask1::solve();
	else if(C==3||C==4) Subtask::solve();
	else Subtaskk::solve();
	return 0;
}
