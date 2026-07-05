// GZ-026 王乾隆 贵阳市云城中学 
#include <bits/stdc++.h>
#define X first
#define Y second
#define rep(i, a, b) for (int i = (a); i <= (b); i++)
#define per(i, a, b) for (int i = (a); i >= (b); i--)
#define mp make_pair
#define pb push_back
using namespace std;
typedef long long int ll;
using pii = pair<int, int>;
constexpr int maxn = 5e3 + 10, N = maxn - 5, mod = 998244353;
inline ll ksm(ll a, ll b = mod - 2) {
	ll ls = 1;
	while (b) {
		if (b & 1) ls = ls * a % mod;
		a = a * a % mod; b >>= 1;
	}
	return ls;
}
/*
很简单，我枚举根所在的重链
根据这个重链，我们可以直接算出得到这条重链的概率
然后转移到若干子树中 
f[i] 为以 i 为根，所有儿子到根的期望轻边数
枚举重链 u->x，重链上所有其他子树的期望轻边数 +1
f[u] += P(u -> x) * sum (f[v] + 1)

问题来了，怎么计算取到一个重链的概率

因为我是以正比于重链长度的概率取一个重儿子，于是我猜测可以求出重链的期望长度，然后用期望长度正比来做
g[u] 为以 u 为根的期望重链长度
转移显然 
假了
好的，那咋办，硬着头皮做吧
注意到有一个特殊性质，是跟深度有关的，这感觉是 NOIP T3 啊、
所以这个枚举子树，计算重链概率应该错不了

h[u][i] 为以 u 为根的子树，满足儿子重链长度为 i 的概率 

h[v][i] 怎么转移到 h[u][i + 1]
我们先把所有 h[v][i] 卷起来得到 s[u][i] 为 u 的儿子重链长度之和为 i 的概率

然后枚举这个和，再枚举长度，每个 h[v][i] 乘上概率转移到 h[u][i + 1] 

把这个玩意归约到树上背包 

h[u][i] 为 u 的子树，儿子重链长度之和为 i 的概率

t[u][i] 为 u 的子树，重链长度恰好为 i 的概率 

至于重剖去掉 v 之后的背包，我想我做一个退背包即可 
*/
ll f[maxn], h[maxn][maxn], t[maxn][maxn], S[maxn], Q[maxn], iv[maxn], rd[maxn]; 
int Cid, T, n, sz[maxn], dfn[maxn], id[maxn], dct, fa[maxn];
vector<int> g[maxn];
void dfs(int u, int F) {
	fa[u] = F; sz[u] = 1; id[dfn[u] = ++dct] = u; 
	for (int v : g[u]) {
		if (v == F) continue;
		dfs(v, u); sz[u] += sz[v]; ++rd[u];
	}
}
void dp1(int u) {
	if (sz[u] == 1) return t[u][0] = 1, void();
	h[u][0] = 1;
	// 让每次 +1...i 变成 +0...i-1，方便背包
	// 则最后真实的权是 i + rd[u] 
	for (int v : g[u]) {
		if (v == fa[u]) continue;
		dp1(v); 
		per(i, sz[u], 1) {
			rep(j, 0, min(sz[v], i)) h[u][i] = (h[u][i] + h[u][i - j] * t[v][j] % mod * iv[i + rd[u]]) % mod;
		}
		// if (u == 2) cout << "wtf:" << h[u][2] << "\n";
	} 
	// if (u == 2) cout << h[u][0] << " " << "\n", exit(0);
	// cout << "qwq:" << t[2][1] << " " << t[3][0] << " " << t[2][0] << " " << h[1][1] << "\n";
	for (int v : g[u]) {
		if (v == fa[u]) continue;
		rep(i, 1, sz[u]) per(j, 0, min(sz[v], i)) h[u][i] = (h[u][i] - h[u][i - j] * t[v][j] % mod + mod) % mod;
		rep(i, 0, sz[u]) rep(j, 0, min(sz[v], i)) t[u][j + 1] = (t[u][j + 1] + t[v][j] * h[u][i - j] % mod * iv[i + rd[u]] % mod) % mod;
		// cout <<  
		per(i, sz[u], 1) rep(j, 0, min(sz[v], i)) h[u][i] = (h[u][i] + h[u][i - j] * t[v][j] % mod) % mod;
	}
	/*
	if (u == 1) {
		cout << t[2][1] << " " << t[3][0] << " " << t[2][0] << " " << h[1][1] << "\n";
		cout << t[1][1] << " " << t[1][2] << " " << h[1][1] << " " << t[3][0] << " \n", exit(0);
	}
	*/
	/*
	if (h[u] != -1) return h[u];
	else if (sz[u] == 1) return h[u] = 1;
	ll W = 0; h[u] = S[u] = 0;
	for (int v : g[u]) {
		if (v == fa[u]) continue;
		S[u] += dp1(v);  
	}
	// if (u == 1) cout << W << " " << h[1] << " " << h[2] << " " << h[3] << " " << h[4] << "\n";
	// h[u] = h[v] + 1 的概率是 h[v] / W
	ll D = ksm(S[u]); S[u] = D;
	for (int v : g[u]) if (v != fa[u]) h[u] = (h[u] + (h[v] + 1) * h[v] % mod * D % mod) % mod;
	return h[u];
	*/
} 
ll GF(int u, int v, int k) {
	// v 是 u 的儿子，计算当 v 的重链长度为 k 的时候，v 是 u 的重儿子的概率
	ll sum = 0;
	rep(i, 1, sz[u]) per(j, 1, min(sz[v], i)) h[u][i] = (h[u][i] - h[u][i - j] * t[v][j] % mod + mod) % mod;
	// cout << "wtf:" << h[2][1] << " " << h[u][1] << " " << t[v][1] << "\n";
	rep(i, k, sz[u]) sum = (sum + h[u][i - k] * t[v][k] % mod * iv[i + rd[u]] % mod) % mod;
	per(i, sz[u], 1) rep(j, 1, min(sz[v], i)) h[u][i] = (h[u][i] + h[u][i - j] * t[v][j] % mod) % mod;
	// cout << u << " " << v << " " << k << " " << sum << "\n";
	return sum;
}
/*
0 1
5
1 2
1 3
2 4
2 5
*/
ll dp2(int u) {
	// f[u] u 子树内轻边数量的期望和 
	if (f[u] != -1) return f[u];
	else if (sz[u] == 1) return f[u] = 0; f[u] = 0;
	for (int v : g[u]) if (v != fa[u]) dp2(v), Q[u] = (Q[u] + f[v]) % mod;
	rep(w, dfn[u], dfn[u] + sz[u] - 1) {
		int x = id[w]; ll D = 1, W = 0; int ct = 1;
		if (sz[x] == 1) {
			// 枚举 u->x，x 是重链底端，求出得到这个重链的概率，最后根据期望的线性性直接算答案 
			while (x != u) {
				D = D * GF(fa[x], x, ct) % mod;
				W = (W + (Q[fa[x]] - f[x] + sz[fa[x]] - sz[x] - 1) % mod + mod) % mod;
				// if (x == 3) cout << "wtf:" << sz[fa[x]] - sz[x] - 1 << "\n";
				x = fa[x];
				++ct;
			}
			f[u] = (f[u] + W * D % mod) % mod;
			// if (u == 2) cout << "qwq:" << D << " " << W << " " << f[u] << " " << W * D << "\n";
		} 
	}
	// if (u == 2) cout << "2is : " << f[u] << "\n";
	return f[u];
}
int fr[maxn], to[maxn], tg[maxn], son[maxn], dep[maxn]; 
int ck(int u) {
	int ww = 0, fg = 1;
	for (int v : g[u]) {
		if (v == fa[u]) continue;
		rep(i, 1, n - 1) if ((fr[i] == u && to[i] == v || fr[i] == v && to[i] == u) && tg[i]) ++ww, son[u] = v;
		// cout << u << " " << son[u] << " " << ww << " " << tg[4] << " " << fr[4] << " " << u << " " << to[4] << " " << v << "\n";
		fg &= ck(v); 
	}
	// if (sz[u] !=)cout << u << " " << son[u] << " " << ww << "\n";
	if (sz[u] != 1 && (!son[u] || ww != 1)) return 0;
	dep[u] = dep[son[u]] + 1;
	return fg;
}
ll FM, FZ;
void calc(int u, int k) {
	ll sum = 0;
	for (int v : g[u]) {
		if (v == fa[u]) continue;
		sum += dep[v];
	}
	if (sz[u] != 1) FM = FM * dep[son[u]] % mod * ksm(sum) % mod;
	FZ = (FZ + k) % mod;
	for (int v : g[u]) {
		if (v == fa[u]) continue;
		if (v == son[u]) calc(v, k);
		else calc(v, k + 1);
	}
}
void solve() {
	memset(f, -1, sizeof(f));
	// memset(h, -1, sizeof(h));
	// 1 0 0 1
	scanf("%d", &n); 
	rep(i, 1, n) iv[i] = ksm(i), g[i].clear();
	for (int i = 1, u, v; i < n; i++) scanf("%d%d", &u, &v), g[u].pb(v), g[v].pb(u), fr[i] = u, to[i] = v;
	if (n == 1) { puts("0"); return; }
	dfs(1, 0);
	if (Cid <= 5) {
		ll ans = 0;
		tg[1] = 1, tg[4] = 1;
		// cout << ck(1) << "\n"; exit(0);
		for (int s = 0; s < (1 << n - 1); s++) {
			rep(i, 1, n - 1) tg[i] = (s >> i - 1 & 1);
			rep(i, 1, n) son[i] = dep[i] = 0;
			if (!ck(1)) continue;
			/* 
			cout << "wtf\n";
			rep(i, 1, n - 1) if (tg[i]) cout << fr[i] << " " << to[i] << "\n";
			rep(i, 1, n) cout << i << ": " << son[i] << " " << dep[i] << "\n"; 
			*/ 
			FZ = FM = 1; calc(1, 0);
			ans = (ans + FZ * FM % mod) % mod;
		}
		printf("%lld\n", (ans - 1 + mod) % mod);
	}
	else if (Cid >= 6 && Cid <= 7) { 	
		puts("0"); return; 
	}
	else {	
		dp1(1); 
		dp2(1);
		printf("%lld\n", f[1]);
	}
	// cout << h[1] << " " << 8 * ksm(3) % mod << "\n";
}
int main() {
	// 每一个不曾起舞的日子，都是对生命的辜负 
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout); 
	scanf("%d%d", &Cid, &T);
	while (T--) solve();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8


0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8


0 1
7
1 2
2 3
1 4
4 5
5 6
4 7

*/
