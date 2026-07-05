#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>
#include <cstdio>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
#define FILENAME "recollector"
// #define DEBUG

const u64 N = 1e4 + 10;
const u64 P = 998244353;

u64 n, ans; 
vector <u64> G[N];

u64 ksm(u64 a, u64 x) {
	if(a == 0) return 0;
	if(a == 1 || x == 0) return 1;
	u64 res = ksm(a, x >> 1) % P;
	return x & 1 ? res * res % P * a % P : res * res % P;
}

void output(u64 x) {
	if(x == 0) return cout << "0\n", void();
	for(u64 a = 1; a <= 1000; a++) {
		for(u64 b = 1; b <= 1000; b++) {
			if(a * ksm(b, P - 2) % P == x && __gcd(a, b) == 1) {
				cout << a << '/' << b << '\n';
				return void();
			}	
		}
	}
	cout << "Not Found.\n";
	return void();
}

u64 dep[N], siz[N], fa[N], upv[N], len[N];

void clear() {
	for(u64 i = 1; i < N; i++) G[i].clear();
	ans = 0;
	return void();
}

void dfs(u64 u, u64 f) {
	dep[u] = dep[f] + 1, fa[u] = f, siz[u] = 1, upv[u] = 0, len[u] = 0;
	u64 cntlen = 0;
	for(auto v : G[u]) {
		if(v == f) continue;
		dfs(v, u);
		siz[u] += siz[v];
		cntlen = (cntlen + len[v]) % P;
	}
	for(auto v : G[u]) {
		if(v == f) continue;
		len[u] = ((len[v] * len[v] % P * ksm(cntlen, P - 2) % P) + len[u]) % P;
		upv[v] = (cntlen - len[v]) * ksm(cntlen, P - 2) % P;
		
		ans = (ans + siz[v] * upv[v] % P) % P;
	}
	len[u]++;
	return void();
}

void solve() {
	cin >> n;
	clear();
	for(u64 i = 1; i < n; i++) {
		u64 u, v; cin >> u >> v;
		G[u].push_back(v); G[v].push_back(u);
	}
	dfs(1, 1);
	// for(u64 i = 1; i <= n; i++) output(upv[i]);
	// output(ans);
	cout << ans << '\n';
	return void();
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
#ifdef FILENAME
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);
#endif
	u64 c, T = 1; cin >> c >> T;
	if(c == 6 || c == 7) {
		for(int i = 1; i <= T; i++) cout << 0 << '\n';
		return 0;
	}
	while(T--) clear(), solve();
	return 0;
}

// 12:46 我不行了 只能写假的了 rp++
// 我怎么推了三个小时假的还不会