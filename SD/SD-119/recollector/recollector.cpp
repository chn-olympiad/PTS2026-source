#include<bits/stdc++.h>
#define int long long
using namespace std; 
const int maxn = 5e3 + 100; 
const int mod = 998244353; 
int inv[maxn]; 
int siz[maxn], dl[maxn]; 
int sum[maxn], dep[maxn]; 
struct Edge {
	int to, nxt; 
} g[maxn << 2]; 
int cnt = 0, h[maxn]; 
int ans = 0; 
int f[maxn], k[maxn]; 

void add(int u, int v) {
	g[++cnt].to = v; 
	g[cnt].nxt = h[u]; 
	h[u] = cnt; 
}
int fp(int a, int b) {
	int res = 1; 
	while(b) {
		if(b & 1) {
			res = res * a % mod; 
		}
		a = a * a % mod; 
		b >>= 1; 
	}
	return res; 
}
void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1; 
	siz[u] = 0; 
	dl[u] = 1; 
	for(int i = h[u]; i; i = g[i].nxt) {
		int v = g[i].to; 
		if(v == fa) continue; 
		siz[u] ++; 
		dfs(v, u); 
		dl[u] = max(dl[u], dl[v] + 1); 
	}
}
void dfs2(int u, int fa) {
	// sum[u] = 0; 
	for(int i = h[u]; i; i = g[i].nxt) {
		int v = g[i].to; 
		if(v == fa) continue; 
		sum[u] += dl[v]; 
		// cout << u << ":" << sum[u] << '\n'; 
		dfs2(v, u); 
	}
}
void dfs3(int u, int fa) {
	f[u] = (f[fa] % mod + (sum[fa] - dl[u]) * inv[sum[fa]] % mod) % mod; 
	ans = (ans + f[u]) % mod; 
	// cout << u << ":" << fa << ' ' << dl[u] << ' ' << sum[fa] << '\n'; 
	// cout << f[u] << '\n'; 
	for(int i = h[u]; i; i = g[i].nxt) {
		int v = g[i].to; 
		if(v == fa) continue; 
		dfs3(v, u); 
	}
}

signed main() {
	freopen("recollector.in", "r", stdin); 
	freopen("recollector.out", "w", stdout); 
	ios :: sync_with_stdio(false); cin.tie(0), cout .tie(0); 
	int c, T; cin >> c >> T; 
	inv[1] = 1; 
	for(int i = 2; i <= maxn; i++) {
		inv[i] = fp(i, mod - 2); 
	}
	while(T --) {
		ans = 0; cnt = 0; k[0] = 1; 
		int n; cin >> n; 
		for(int i = 1; i<=n; i++) {
			h[i] = 0; 
		}
		for(int i = 1; i<n; i++) {
			int u, v; cin >> u >> v; 
			add(u, v); 
			f[i] = siz[i] = dl[i] = sum[i] = 0; 
		}
		// cnt = 0; 
		dfs(1, 0); dfs2(1, 0); 
		dfs3(1, 0); 
		cout << ans << '\n'; 
		/*for(int i = 1; i<=n; i++) {
			cout << i << ' ' << sum[i] << '\n'; 
		}*/
	}

	return 0; 
}


