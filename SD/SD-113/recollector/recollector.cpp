#include <bits/stdc++.h>

bool MED;
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned int;
using uc = unsigned char;
using db = double;
using namespace std;

const int N = 5005, mod = 998244353;
int CC, n, siz[N];
i64 fac[N], ifac[N], inv[N], res, tmp[2][N], g[N], f[N][N];
vector<int> G[N];
template<typename T, typename U> inline void add(T &x, const U &y) {
	x = (x + y) % mod;
}
i64 qpow(i64 x, int y) {
	i64 res = 1;
	while(y) {
		if(y & 1) res = res * x % mod;
		x = x * x % mod, y >>= 1;
	} return res;
} 
void init() {
	fac[0] = ifac[0] = 1;
	for(int i = 1; i < N; i++) fac[i] = fac[i - 1] * i % mod;
	ifac[N - 1] = qpow(fac[N - 1], mod - 2);
	for(int i = N - 2; i; i--) ifac[i] = ifac[i + 1] * (i + 1) % mod;
	for(int i = 1; i < N; i++) inv[i] = fac[i - 1] * ifac[i] % mod;
}
void dfs(int u, int fa) {
	siz[u] = 1;
	if(G[u].size() == 1 && u != 1) {
		f[u][1] = 1;
		return ;
	}
	for(auto v : G[u]) {
		if(v == fa) continue;
		dfs(v, u), siz[u] += siz[v];
	}
	for(auto v : G[u]) {
		if(v == fa) continue;
		int sz = 0, now = 0;
		memset(tmp, 0, sizeof tmp);
		tmp[0][0] = 1;
		for(auto s : G[u]) {
			if(s == fa || s == v) continue;
			now ^= 1;
			for(int i = 0; i <= sz + siz[s]; i++) tmp[now][i] = 0;
			for(int i = 0; i <= sz; i++)
				for(int j = 0; j <= siz[s]; j++)
					add(tmp[now][i + j], tmp[now ^ 1][i] * f[s][j] % mod);
			sz += siz[s];
		}
		for(int i = 1; i <= siz[v]; i++) {
			i64 num = 0; 
			for(int j = 0; j <= sz; j++) {
				add(num, f[v][i] * tmp[now][j] % mod * inv[i + j] % mod * i % mod);
			}
			add(g[v], num);
			add(f[u][i + 1], num);
		}
		add(res, 1ll * (1 + mod - g[v]) * siz[v]);
	}
}
void Main() {
	cin >> n, res = 0;
	for(int i = 1, x, y; i < n; i++) {
		cin >> x >> y;
		G[x].push_back(y), G[y].push_back(x);
	}
	dfs(1, 0);
	cout << res << "\n";
	memset(g, 0, sizeof g), memset(f, 0, sizeof f);
	for(int i = 1; i <= n; i++) G[i].clear();
}

bool MST;
int main() {
	freopen("recollector.in", "r", stdin), freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
//	fprintf(stderr, "%.3lf MB\n", (&MED - &MST) / 1048576.0);
	int TC; init(); cin >> CC >> TC; while(TC--) Main();
	return 0;
}
//Win@2026SX_Day1#AK! 
//NOIP 128pts2=。 求省队教程。 
//好，开题。
//D1T1是啥。
//玩几把但了不会。
//首先排除简单dp。
//往树上背包的方向上考虑。
//我们需要知道的是关于树上每个点 其方案数和每个方案的节点所在重链的长度和。
//知道了这个之后，容易推某个边成为重边的概率。
//那我他妈是不是爆标了。
//大概率假。不管了试试。

// 事实上是 我们怀着热爱与梦想学习竞赛，却又是一次次的心碎。
// 但是如果再给我一次机会选择，我还是会选择它。
// 释怀了，NOIP2026见。 
