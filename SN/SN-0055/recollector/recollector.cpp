#include<bits/stdc++.h>
using namespace std;
constexpr int N = 5e3 + 7, mod = 998244353;
int n;
struct edge {
	int to, val;
	bool b;
	edge(const int x): to(x), b(false) {}
};
vector<edge> g[N];
int qpow(int b, int e) {
	int res = 1;
	while(e) {
		if(e & 1) res = 1LL * res * b % mod;
		b = 1LL * b * b % mod;
		e >>= 1;
	}
	return res;
}
#define inv(x) qpow(x, mod - 2)
int f[N];
void init(const int u) {
	for(const auto it : g[u]) {
		const int v = it.to;
		if(v == f[u]) continue;
		f[v] = u, init(v);
	}
}
int l[N];
void dfs1(const int u) {
	l[u] = 1;
	int sum = 0;
	for(const auto it : g[u]) {
		const int v = it.to;
		if(v == f[u]) continue;
		dfs1(v);
		if(it.b) l[u] = l[v] + 1;
		sum += l[v];
	}
	if(!sum) return;
	const int isum = inv(sum);
	for(auto &it : g[u]) {
		const int v = it.to;
		if(v == f[u]) continue;
		it.val = 1LL * l[v] * isum % mod;
	}
}
int cnt[N];
void dfs2(const int u) {
	for(const auto it : g[u]) {
		const int v = it.to;
		if(v == f[u]) continue;
		cnt[v] = cnt[u] + !it.b;
		dfs2(v);
	}
}
int ans;
void solve(const int i) {
	if(i > n) {
		dfs1(1), cnt[1] = 0, dfs2(1);
		int res = 0;
		for(int i = 1; i <= n; ++i) if((res += cnt[i]) >= mod) res -= mod;
		for(int i = 1; i <= n; ++i) for(const auto it : g[i]) {
			const int j = it.to;
			if(f[j] == i && it.b) res = 1LL * res * it.val % mod;
		}
		if((ans += res) >= mod) ans -= mod;
		return;
	}
	bool flag = true;
	for(auto &it : g[i]) {
		const int j = it.to;
		if(j == f[i]) continue;
		flag = false, it.b = true;
		solve(i + 1);
		it.b = false;
	}
	if(flag) solve(i + 1);
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr), cout.tie(nullptr);
	int C, T; cin >>C >>T;
	while(T--) {
		cin >>n;
		for(int i = 1; i <= n; ++i) g[i].clear();
		for(int i = 2, u, v; i <= n; ++i) cin >>u >>v,
			g[u].emplace_back(v), g[v].emplace_back(u);
		init(1), ans = 0, solve(1), cout <<ans <<'\n';
	}
	return 0;
}
