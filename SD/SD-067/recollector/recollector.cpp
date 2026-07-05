#include <bits/stdc++.h>
#define LF putchar('\n')
#define SP putchar(' ')
#define ll uint64_t
#define ui uint32_t
#define us uint32_t
#define N 5005
#define INF 0x3f3f3f3f
#define mod 998244353
using namespace std;
template<typename T> void read(T& x) {
	x=0; char ch=getchar(); while(ch<'0' || ch>'9') ch=getchar();
	while(ch>='0'&&ch<='9') x=(x<<3)+(x<<1)+(ch&15), ch=getchar();
}
template<typename T, typename... Args> void read(T& x, Args&... args) { read(x); read(args...); }
template<typename T> void write(T x) {
	if(x==0) { putchar('0'); return ; } if(x<0) { putchar('-'); x=-x; }
	us a[25], c=0; while(x) a[++c]=x%10, x/=10; while(c) putchar(a[c--]|48);
}
template<typename T, typename... Ts> void write(T x, Ts... args) { write(x); if(sizeof...(args)!=0) { SP; write(args...); } }
struct Edge { us to, nxt; } edge[N<<1];
ll f[N][N], ans, is_add[N], len[N][N], sl[N], siz[N];
us n, x, y, dep[N], head[N], idx;
vector<ui> G[N];
void add(const us u, const us v) {
	edge[++idx].to=v, edge[idx].nxt=head[u], head[u]=idx;
}
ll ad(const ll u) {
	return u<mod ? u : u-mod;
}
ll qp(ll a, ll b) {
	ll res=1;
	while(b) {
		if(b&1)
			res=res*a%mod;
		a=a*a%mod, b>>=1;
	}
	return res;
}
void dfs(const us u, const us fa) {
	dep[u]=dep[fa]+1, sl[u]=0, siz[u]=1, is_add[u]=0, G[u].clear();
	for(us i=1; i<=n; ++i)
		len[u][i]=0;
	for(us i=head[u]; i; i=edge[i].nxt) {
		const us v=edge[i].to;
		if(v==fa)
			continue;
		dfs(v, u);
		for(us i=1; i<=n; ++i)
			len[u][i+1]+=len[v][i];
		siz[u]+=G[v][G[v].size()-1];
	}
	for(us i=1; i<=n; ++i) {
		if(len[u][i])
			G[u].push_back(i), sl[u]+=len[u][i]-1;
	}
	if(!sl[u])
		sl[u]=len[u][1]=1, G[u].push_back(1);
	for(us i=1; i<=n; ++i)
		if(len[u][i])
			len[u][i]=len[u][i]*qp(sl[u], mod-2)%mod;
	for(us i=head[u]; i; i=edge[i].nxt) {
		const us v=edge[i].to;
		if(v==fa)
			continue;
		for(ui p : G[v])
			is_add[v]=(is_add[v]+len[u][p]*(siz[u]-p)%mod*qp(siz[u], mod-2))%mod;
	}
}
void fun(const us u, const us fa) {
	f[u][0]=f[fa][0]*(mod+1-is_add[u])%mod;
	for(us j=1; j<=n; ++j)
		f[u][j]=(f[fa][j]*(mod+1-is_add[u])+f[fa][j-1]*is_add[u])%mod;
	for(us i=head[u]; i; i=edge[i].nxt) {
		const us v=edge[i].to;
		if(v==fa)
			continue;
		fun(v, u);
	}
}
void solve() {
	read(n);
	for(ui i=1; i<=n; ++i)
		head[i]=0;
	idx=0;
	for(us i=1; i<n; ++i) {
		read(x, y);
		add(x, y);
		add(y, x);
	}
	dfs(1, 0);
	f[1][0]=1, ans=0;
	for(us i=head[1]; i; i=edge[i].nxt)
		fun(edge[i].to, 1);
	for(us i=1; i<=n; ++i)
		for(us j=1; j<=n; ++j)
			ans=(ans+f[i][j]*j)%mod;
	write(ans);
	LF;
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ui c, T;
	read(c, T);
	while(T--)
		solve();
	return 0;
}
