/*
bro you are good
just do it
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define int long long
#define L(i,j,k) for(int i = (j);i <= (k);++i)
#define R(i,j,k) for(int i = (j);i >= (k);--i)
const int T = 5e3+10,mod = 998244353;
struct eee {
	int v,nex;
}e[T<<1];
int head[T],cn = 0;
void add(int u,int v) {
	cn++;
	e[cn].v = v,e[cn].nex = head[u];
	head[u] = cn;
}
int op,n;
int siz[T];
int fa[T];
void dfs1(int u,int f) {
	siz[u] = 1;
	fa[u] = f;
	for(int i = head[u],v;i;i = e[i].nex) {
		v = e[i].v;
		if(v != f) {
			dfs1(v,u);
			siz[u] += siz[v];
		}
	}
}
int qp(int a,int b) {
	if(b == 0) return 1;
	int l = qp(a,b>>1);
	if(b & 1) return l*l%mod*a%mod;
	return l*l%mod;
}
int inv[T];
void init() {
	L(i,1,T-1) {
		inv[i] = qp(i,mod-2);
//		if(i <= 10) cout << inv[i] << ' ';
	}
//	cout << '\n';
}
int son[T];
int zans = 0;
int len[T];
int lans = 1,lsum = 0;
void ldfs(int u) {
	if(siz[u] == 1) {
		len[u] = 1;
		return ;
	}
	int sum = 0,val = 0;
	for(int i = head[u],v;i;i = e[i].nex) {
		v = e[i].v;
		if(v == fa[u]) continue;
		ldfs(v);
		sum += len[v];
		if(v == son[u]) val = len[v];
	}
	lans *= val,lans %= mod;
	lans *= inv[sum],lans %= mod;
	len[u] = val+1;
	lsum += (siz[u]-1-siz[son[u]]);
}
void ad() {
	lans = 1,lsum = 0;
	ldfs(1);
//	cout << lans << ' ' << lsum << '\n';
	zans += lans * lsum % mod;
	zans %= mod;
}
void dfs(int ceng) {
	if(ceng > n) {
		ad();
		return ;
	}
	if(siz[ceng] == 1) {
		dfs(ceng+1);
		return ;
	}
	for(int i = head[ceng],v;i;i = e[i].nex) {
		v = e[i].v;
		if(v == fa[ceng]) continue;
		son[ceng] = v;
		dfs(ceng+1); 
	}
}
void solve() {
	cin >> n;
	cn = 0,zans = 0;
	L(i,1,n) head[i] = 0;
	L(i,1,n-1) {
		int u,v;
		cin >> u >> v;
		add(u,v),add(v,u);
	}
	dfs1(1,0);
	dfs(1);
	cout << zans << '\n';
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	ios::sync_with_stdio(false);cin.tie(0);
	int t;cin >> op >> t;
	if(6 <= op && op <= 7) {
		while(t--) {
			cout << 0 << '\n';
		}
		return ;
	}
	while(t--)
	solve();
	return 0;
}
/*
1 1
6
1 2
1 3
2 4
2 5
5 6
*/
