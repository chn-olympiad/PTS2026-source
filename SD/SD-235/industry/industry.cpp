#include<bits/stdc++.h>
#define gt getchar
#define pt putchar
#define fst first
#define scd second
#define pb push_back
#define eb emplace_back
#define SZ(s) ((int)s.size())
#define all(s) s.begin(),s.end()
typedef long long ll;
typedef double db;
typedef long double ld;
typedef unsigned long long ull;
typedef unsigned int uint;
const int N=1e5+5;
using namespace std;
typedef pair<int,int> pii;
template<class T,class I> inline bool chkmax(T &a,I b){return a<b?a=b,1:0;}
template<class T,class I> inline bool chkmin(T &a,I b){return a>b?a=b,1:0;}
inline bool __(char ch){return ch>=48&&ch<=57;}
template<class T> inline void read(T &x){
	x=0;bool sgn=0;char ch=gt();
	while(!__(ch)) sgn|=(ch=='-'),ch=gt();
	while(__(ch)) x=(x<<1)+(x<<3)+(ch&15),ch=gt();
	if(sgn) x=-x;
}
template<class T,class ...I> inline void read(T &x,I &...x1){
	read(x);
	read(x1...);
}
template<class T> inline void print(T x){
	static char stk[70];short top=0;
	if(x<0) pt('-');
	do{stk[++top]=((x<0)?(-(x%10)+48):(x%10+48)),x/=10;}while(x);
	while(top) pt(stk[top--]);
}
template<class T> inline void printsp(T x){
	print(x);
	putchar(' ');
}
template<class T> inline void println(T x){
	print(x);
	putchar('\n');
}
int c,n,m;
vector<int> ed[N];
namespace Sub1{
	const int M=15;
	int fa[M],cmp[M][M][M],dfn_L[M],dfn_R[M],ti,seq[M],dep[M];
	void dfs(int u){
		seq[dfn_L[u]=++ti]=u;
		for(int v:ed[u]){
			if(v==fa[u]) continue;
			fa[v]=u,dep[v]=dep[u]+1,dfs(v);
		}
		dfn_R[u]=ti;
	}
	vector<int> id[M][M];
	bool vis[M][M];
	inline void build(int rt,int u);
	inline int sgn(int u,int v){return (u>v)?1:(u==v?0:2);}
	int comp(int rt,int u,int v){
		if(!u||!v) return sgn(u,v);
		if(~cmp[rt][u][v]) return cmp[rt][u][v];
		build(rt,u),build(rt,v);
		for(int i=0;i<min(SZ(id[rt][u]),SZ(id[rt][v]));++i){
			int x=comp(rt,id[rt][u][i],id[rt][v][i]);
			if(x) return x;
		}
		return sgn(SZ(id[rt][u]),SZ(id[rt][v]));
	}
	inline void build(int rt,int u){
		if(vis[rt][u]) return;
		vis[rt][u]=1;
		for(int i=dfn_L[u]+1;i<=dfn_R[u];++i) id[rt][u].eb(seq[i]);
		sort(all(id[rt][u]),[&](int x,int y){return comp(rt,x,y)==1;});
	}
	int rk[M][M];
	inline vector<int> path(int u,int v,int o){
		if(!o) return vector<int>{u};
		vector<int> vec;
		if(dep[u]<dep[v]) swap(u,v);
		while(dep[u]>dep[v]) vec.eb(u),u=fa[u];
		while(u!=v) vec.eb(u),vec.eb(v),u=fa[u],v=fa[v];
		vec.eb(u);
		return vec;
	}
	inline void solve(){
		memset(cmp,-1,sizeof(cmp));
		for(int rt=1;rt<=n;++rt){
			fa[rt]=ti=dep[rt]=0;
			dfs(rt);
			for(int i=1;i<=n;++i){
				rk[rt][i]=1;
				for(int j=1;j<=n;++j) rk[rt][i]+=(comp(rt,j,i)==1);
			}
		}
		for(int s,t,ox,oy,r;m;--m){
			read(s,t,ox,oy,r); 
			vector<int> A=path(s,t,ox),Q=path(t,s,oy);
			int ans=0;
			for(int u:A) for(int v:Q) ans+=(rk[u][v]<=r);
			println(ans);
		}
	}
} 
namespace Sub2{
	int R,fa[N],dep[N];
	inline vector<int> path(int u,int v,int o){
		if(!o) return vector<int>{u};
		vector<int> vec;
		if(dep[u]<dep[v]) swap(u,v);
		while(dep[u]>dep[v]) vec.eb(u),u=fa[u];
		while(u!=v) vec.eb(u),vec.eb(v),u=fa[u],v=fa[v];
		vec.eb(u);
		return vec;
	}
	inline int rnk(int u,int v){
		if(u==R){
			if(v==R) return 1;
			return 2;
		}else{
			if(u==v) return 1;
			if(v==R) return 2;
			return 3;
		}
	}
	inline void solve(){
		for(int i=1;i<=n;++i) if(SZ(ed[i])==n-1) R=i;
		dep[R]=0;
		for(int i=1;i<=n;++i) if(i!=R) fa[i]=R,dep[i]=1;
		for(int s,t,ox,oy,r;m;--m){
			read(s,t,ox,oy,r);
			vector<int> A=path(s,t,ox),Q=path(t,s,oy);
			int ans=0;
			for(int u:A) for(int v:Q) ans+=(rnk(u,v)<=r);
			println(ans);
		}
	}
}
namespace Sub3{
	int fa[N],st[N][22],dfn[N],ti,dep[N];
	void dfs(int u){
		st[dfn[u]=++ti][0]=fa[u];
		for(int v:ed[u]){
			if(v==fa[u]) continue;
			fa[v]=u,dep[v]=dep[u]+1,dfs(v);
		}
	}
	inline int get(int u,int v){return dfn[u]<dfn[v]?u:v;}
	inline void build_st(){
		for(int j=1;(1<<j)<=n;++j){
			for(int i=1;i+(1<<j)-1<=n;++i){
				st[i][j]=get(st[i][j-1],st[i+(1<<(j-1))][j-1]);
			}
		}
	}
	inline int LCA(int u,int v){
		if(u==v) return 0;
		u=dfn[u],v=dfn[v];
		if(u>v) swap(u,v);
		u++;
		int k=__lg(v-u+1);
		return get(st[u][k],st[v-(1<<k)+1][k]);
	} 
	inline void solve(){
		dfs(1);
		build_st();
		for(int s,t,ox,oy,r;m;--m){
			read(s,t,ox,oy,r);
			if(ox&&oy) println(dep[s]+dep[t]-2*dep[LCA(s,t)]+1);
			else if(!ox&&!oy) println(s==t);
			else println(1);
		}
	}
}
#define file(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
signed main(){
	file("industry");
	read(c,n);
	for(int u,v,i=1;i<n;++i){
		read(u,v);
		ed[u].eb(v),ed[v].eb(u); 
	}
	read(m); 
	if(max(n,m)<=10) Sub1::solve();
	else if(c==1) Sub2::solve();
	else if(c==2) Sub3::solve();
	return 0;
}
