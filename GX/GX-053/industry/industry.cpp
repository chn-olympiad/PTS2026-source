#include<iostream>
#include<algorithm>
#include<queue>
#include<array>
#include<map>
#include<set>
auto III=freopen("industry.in","r",stdin);
auto OOO=freopen("industry.out","w",stdout);
auto SSS=std::cin.tie(0)->sync_with_stdio(0);
#define vec vector
#define pb push_back
#define arr array
#define SIZ(x) (x).size()
#define ALL(x) begin(x), end(x)
#define RNG(x,l,r) &(x)[l], 1 + &(x)[r]
#define rep(i,l,r) for(int i=(l),i##_=(r); i<=i##_; i++)
#define per(i,l,r) for(int i=(l),i##_=(r); i>=i##_; i--)
inline void tomax(auto&x, auto&&y){ if(y>x) x=y; }
inline void tomin(auto&x, auto&&y){ if(y<x) x=y; }
using namespace std;

constexpr int N=1e5+5;
int tid,n,Q;
vec<int> G[N];

namespace S1{
int rt;
int f(int x,int y){
	if(x==rt){
		if(y==rt) return 1;
		return 2;
	}else{
		if(y==x) return 1;
		if(y==rt) return 2;
		return 3;
	}
}
vec<int> path(int s,int t){
	if(s==t) return {s};
	if(s==rt || t==rt){
		return {s,t};
	}
	return {s,rt,t};
}
void main(){
	rep(i,1,n){
		if(SIZ(G[i])>SIZ(G[rt])){
			rt=i;
		}
	}
	rep(_,1,Q){
		int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
		auto l1=path(s,ox?t:s), l2=path(t,oy?s:t);
		int res=0;
		for(auto x:l1){
			for(auto y:l2){
				res+=f(x,y)<=r;
			}
		}
		cout<<res<<'\n';
	}
}
}

namespace S2{
int f[N];
int fa[20][N],dep[N];
void dfs(int u,int frm){
	fa[0][u]=frm, dep[u]=dep[frm]+1;
	for(auto v:G[u]) if(v!=frm){
		dfs(v,u);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	per(k,19,0)
		if(dep[fa[k][x]] >= dep[y])
			x=fa[k][x];
	if(x==y) return x;
	per(k,19,0)
		if(fa[k][x] != fa[k][y])
			x=fa[k][x], y=fa[k][y];
	return fa[0][x];
}
void main(){
	dfs(1,0);
	rep(k,0,18) rep(i,1,n) fa[k+1][i] = fa[k][fa[k][i]];
	rep(_,1,Q){
		int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
		if(ox && oy){
			int z=lca(s,t);
			cout<<dep[s]+dep[t]-dep[z]-dep[fa[0][z]]<<'\n';
		}else if(ox || oy){
			cout<<1<<'\n';
		}else{
			cout<<0<<'\n';
		}
	}
}
}

namespace bf{
arr<int,2> a[N];
int ans[N],mxd[N],siz[N];
vec<arr<int,3>> q[N];
void dfs(int u,int frm){
	mxd[u]=1, siz[u]=1;
	for(auto v:G[u]) if(v!=frm){
		dfs(v,u);
		tomax(mxd[u], mxd[v]+1);
		siz[u]+=siz[v];
	}
	a[u]={mxd[u],SIZ(G[u])};
}
void main(){
	rep(i,1,Q){
		int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
		q[s].pb({t,r,i});
	}
	rep(rt,1,n){
		dfs(rt,0);
		static arr<int,2> b[N];
		copy(RNG(a,0,n),b);
		sort(RNG(b,1,n),greater<>());
		for(auto [x,r,id]:q[rt]){
			int i=lower_bound(RNG(b,1,n),a[x],greater<>())-b;
			// if(id==1999){
			// 	cout<<i<<' '<<r<<' '<<a[x][0]<<' '<<a[x][1]<<endl;
			// 	rep(i,185,195){
			// 		cout<<b[i][0]<<' '<<b[i][1]<<'\n';
			// 	}
			// }
			ans[id]=i<=r;
		}
	}
	rep(i,1,Q) cout<<ans[i]<<'\n';
}
}

namespace bfa{
int ans[N],mxd[N],siz[N];
vec<arr<int,3>> q[N];
void dfs(int u,int frm){
	mxd[u]=1, siz[u]=1;
	for(auto v:G[u]) if(v!=frm){
		dfs(v,u);
		tomax(mxd[u], mxd[v]+1);
		siz[u]+=siz[v];
	}
}
int cmp(int x,int y){
	if(mxd[x]!=mxd[y]) return mxd[x]>mxd[y];
	int c=min(SIZ(G[x]),SIZ(G[y]));
	rep(i,0,c-1){
		int v1=G[x][i], v2=G[y][i];
		int t=cmp(v1,v2);
		if(t!=-1) return t;
	}
	if(SIZ(G[x])==SIZ(G[y])) return -1;
	return SIZ(G[x])>SIZ(G[y]);
}
void main(){
	rep(i,1,Q){
		int s,t,ox,oy,r; cin>>s>>t>>ox>>oy>>r;
		q[s].pb({t,r,i});
	}
	rep(rt,1,n){
		dfs(rt,0);
		rep(i,1,n){
			sort(ALL(G[i]),[&](int i,int j){ return mxd[i]>mxd[j]; });
		}
		static int b[N];
		rep(i,1,n) b[i]=i;
		sort(RNG(b,1,n),cmp);
		// if(rt==9)rep(i,1,n) cout<<b[i]<<" \n"[i==n];
		for(auto [x,r,id]:q[rt]){
			int i=lower_bound(RNG(b,1,n),x,cmp)-b;
			ans[id]=i<=r;
		}
	}
	rep(i,1,Q) cout<<ans[i]<<'\n';
}
}

signed main(){
[&](){
	cin>>tid;
	cin>>n;
	rep(i,2,n){
		int u,v; cin>>u>>v;
		G[u].pb(v), G[v].pb(u);
	}
	cin>>Q;

	if(tid==1)
		return S1::main();
	if(tid==2)
		return S2::main();
	if(5<=tid && tid<=8)
		return bf::main();
}();
}
