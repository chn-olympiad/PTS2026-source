#include <iostream>
#include <cstring>
#include <cstdio>
#include <algorithm>
#include <vector>
#include <ctime>

const int mod = 998244353;
const int N = 5e3 + 10;
int n, ans, f[N][N], inv[N], g[N], h[N], size[N];
std::vector < int > eg[N];

inline int add (int x, int y) {
	x += y;
	if (x >= mod) x -= mod;
	return x;
}

inline int sub (int x, int y) {
	x -= y;
	if (x < 0) x += mod;
	return x;
}

inline int quickly_pow (int base, int _ = mod - 2) {
	int res = 1;
	while (_) {
		if (_ & 1) res = 1ll * res * base % mod;
		base = 1ll * base * base % mod;
		_ >>= 1;
	}
	return res;
}

void dfs (int x, int fa) {
	f[x][size[x] = 0] = 1;
	for (int to : eg[x]) {
		if (to == fa) continue;
 		dfs(to, x);
 		for (int i = 0; i <= size[x]; i++)
 			g[i] = f[x][i], f[x][i] = 0;
 		for (int i = 0; i <= size[x]; i++)
 			for (int j = 0; j <= size[to]; j++) 
 				f[x][i + j] = add(f[x][i + j], 1ll * g[i] * f[to][j] % mod);
 		size[x] = size[x] + size[to];
	}
	for (int to : eg[x]) {
		if (to == fa) continue;
		int pos = 1;
		while (f[to][pos] == 0 && pos <= size[to]) pos++;
		if (pos > size[to]) continue;
		int tmp = quickly_pow(f[to][pos]);
		for (int i = pos; i <= size[x] - size[to] + pos; i++) {
			g[i] = f[x][i];
			for (int j = pos + 1; j <= std::min(size[to], i); j++) 
				g[i] = sub(g[i], 1ll * g[i - j] * f[to][j] % mod);
			g[i - pos] = 1ll * g[i] * tmp % mod;
		} 
		for (int i = 0; i <= size[x] - size[to]; i++)
			for (int j = 1; j <= size[to]; j++) {
				ans = add(ans, 1ll * size[to] * inv[i + j] % mod * i % mod * f[to][j] % mod * g[i] % mod);
				h[j] = add(h[j], 1ll * g[i] * inv[i + j] % mod * j % mod * f[to][j] % mod);
			}
	}
	size[x]++;
	for (int i = 0; i <= size[x]; i++)
		f[x][i + 1] = h[i], h[i] = 0;
	f[x][0] = 0;
	if (size[x] == 1) f[x][1] = 1;
}

void Main() {
	std::cin >> n;
	ans = 0;
	for (int i = 1; i <= n; i++) eg[i].clear();
	for (int i = 1; i <= n; i++) {
		h[i] = 0, g[i] = 0, size[i] = 0;
		for (int j = 0; j <= n; j++)
			f[i][j] = 0;
	}
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		eg[u].push_back(v); eg[v].push_back(u);
	}
	dfs(1, 0);
	std::cout << ans << '\n';
}

void init () {
	inv[1] = 1;
	for (int i = 2; i < N; i++)
		inv[i] = 1ll * inv[mod % i] * (mod - mod / i) % mod;
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	init(); 
	int type, T = 1;
	std::cin >> type >> T;
	while (T--) Main();
	return 0; 
}
