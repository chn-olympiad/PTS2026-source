#include <bits/stdc++.h>
#define LF putchar('\n')
#define SP putchar(' ')
#define ll unsigned long long
#define ui unsigned int
#define N 1000005
#define M 1000005
#define INF 0x3f3f3f3f
#define mod 998244353
using namespace std;
template<typename T> void read(T& x) {
	x=0; char ch=getchar(); bool f=false; while(ch<'0' || ch>'9') { if(ch=='-') f=true; ch=getchar(); }
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch&15), ch=getchar(); if(f) x=-x;
}
template<typename T, typename... Args> void read(T& x, Args&... args) { read(x); read(args...); }
template<typename T> void write(T x) {
	if(x==0) { putchar('0'); return ; } if(x<0) { putchar('-'); x=-x; }
	ui a[25], c=0; while(x) a[++c]=x%10, x/=10; while(c) putchar(a[c--]|48);
}
template<typename T, typename... Ts> void write(T x, Ts... args) { write(x); if(sizeof...(args)!=0) { SP; write(args...); } }
struct Edge { ui to, nxt; } edge[N<<1];
ui n, m, x, y, head[N], idx, s, e, ox, oy, r, dep[N], fat[N][20];
void add(const ui u, const ui v) {
	edge[++idx].to=v, edge[idx].nxt=head[u], head[u]=idx;
}
void dfs(const ui u, const ui fa) {
	dep[u]=dep[fa]+1, fat[u][0]=fa;
	for(ui i=head[u]; i; i=edge[i].nxt) {
		const ui v=edge[i].to;
		if(v==fa)
			continue;
		dfs(v, u);
	}
}
ui LCA_init(ui s) {
	dfs(s, 0);
	for(ui j=1; j<20; ++j) {
		const ui jj=j-1;
		for(ui i=1; i<=n; ++i)
			fat[i][j]=fat[fat[i][jj]][jj];
	}
}
ui LCA(ui x, ui y) {
	if(dep[x]<dep[y])
		swap(x, y);
	ui t=dep[x]-dep[y], r=0;
	while(t) {
		if(t&1)
			x=fat[x][r];
		++r, t>>=1;
	}
	if(x==y)
		return x;
	for(ui i=19; ~i; --i)
		if(fat[x][i]!=fat[y][i])
			x=fat[x][i], y=fat[y][i];
	return fat[x][0];
}
namespace Solve1 {
	void dfs(const ui u, const ui fa) {
		
	}
	void solve() {
		
	}
}
namespace Solve2 {
	void solve() {
		LCA_init(1);
		while(m--) {
			read(s, e, ox, oy, r);
			if(!ox&&!oy) {
				if(s!=e)
					puts("0");
				else
					puts("1");
			}
			else if(ox&&oy) {
				const ui lca=LCA(s, e);
				printf("%u\n", dep[s]-dep[lca]+dep[e]-dep[lca]+1);
			}
			else
				puts("1");
		}
	}
}
namespace Solve3 {
	ui f[2005][2005], a[2005], root;
	vector<ui> G[2005][2005];
	void fun(const ui u, const ui fa) {
		f[root][u]=0;
		for(ui i=head[u]; i; i=edge[i].nxt) {
			const ui v=edge[i].to;
			if(v==fa)
				continue;
			fun(v, u);
			G[root][u].push_back(f[root][v]);
			for(ui p : G[root][v])
				G[root][u].push_back(p);
		}
		if(!f[root][u])
			f[root][u]=1;
	}
	void solve() {
		for(ui i=1; i<=n; ++i) {
			fun(root=i, 0);
		}
		for(ui i=1; i<=m; ++i) {
			read(s, e, ox, oy, r);
		}
		
	}
}
void init() {
	read(n);
	for(ui i=1; i<n; ++i) {
		read(x, y);
		add(x, y);
		add(y, x);
	}
	read(m);
}
void solve() {
	while(m--) {
		read(s, e, ox, oy, r);
		
	}
}
int main() {
	freopen("industy.in", "r", stdin);
	freopen("industy.out", "w", stdout);
	ui T;
	read(T);
	init();
	if(T==1)
		Solve2 :: solve();
	else if(T==2)
		Solve2 :: solve();
	else if(T<9)
		Solve2 :: solve();
	else
		Solve2 :: solve();
	return 0;
}
