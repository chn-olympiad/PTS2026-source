#include <bits/stdc++.h>
#define int long long
using namespace std;
#define mod 998244353
#define adebug(x, l, r) cout << #x << '[' << l << ',' << r << "] = ["; for (int III = l; III <= r; III++) cout << x[III] << ','; cout << ']' << endl;
#define adebugf(x, l, r) cout << #x << '[' << l << ',' << r << "] = ["; for (int III = l; III <= r; III++) cout << x[III] * 24 % mod << "/24,"; cout << ']' << endl;
int C, T, n, ans, dp[5005][5005], tmp_dp[5005], ttdp[5005], po[5005], dep[5005], sz[5005], h[5005], INV[5005];
//        i 为根的链的长度为 j 的概率  儿子链长和=j概率   同上    除了现在计算的，同上
vector<int> e[5005];
// 只需要维护期望，把原问题转化为每个点深度-重边数量
// 深度和好处理，重边经过数量期望和的贡献挂在重边上
// 子树内的贡献和子树外的形态无关，求出每个点为根子树内的重链的每种长度的期望，求出每个边成为的重边的概率，合并出爹的 DP 和答案
// 树形背包板子+那个可撤销背包的 trick
// 背包是用乘法合并价值（概率），撤销的时候为了保证复杂度，只撤销有用的部分
void exgcd(int x, int y, int &a, int &b) {
	if (x == 0) {
		a = 0;
		b = 1;
		return;
	}
	exgcd(y % x, x, b, a);
	a -= y / x * b;
}
int inv(int x) {
	int a, b;
	exgcd(x, mod, a, b);
	return a < 0 ? a + mod : a;
}
void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1;
	sz[u] = h[u] = 1;
	int maxm = 0;
	for (int v : e[u]) {
		if (v == fa) {
			continue;
		}
		dfs(v, u);
		sz[u] += sz[v];
		maxm += h[v];
		h[u] = max(h[u], h[v] + 1);
	}
	if (sz[u] == 1) {
		dp[u][1] = 1;
		return;
	}
	// cout << "calc " << u << endl;
	tmp_dp[0] = 1;
	for (int i = 1; i <= maxm; i++) {
		tmp_dp[i] = 0;
	}
	int lim = 0;
	for (int v : e[u]) {
		if (v == fa) {
			continue;
		}
		for (int i = lim + h[v]; i >= 0; i--) {
			tmp_dp[i] = 0;
			for (int j = max(0ll, i - h[v]), lim_j = min(lim, i - 1); j <= lim_j; j++) {
				tmp_dp[i] += tmp_dp[j] * dp[v][i - j];
				tmp_dp[i] %= mod;
			}
		}
		lim += h[v];
	}
	for (int v : e[u]) {
		if (v == fa) {
			continue;
		}
		for (int i = 0; i <= lim; i++) {
			ttdp[i] = tmp_dp[i];
		}
		for (int i = lim - h[v]; i >= 0; i--) {
			po[i] = ttdp[i + h[v]] * inv(dp[v][h[v]]);
			po[i] %= mod;
			for (int j = 1; j <= h[v]; j++) {
				ttdp[i + j] -= po[i] * dp[v][j];
				ttdp[i + j] %= mod;
				if (ttdp[i + j] < 0) ttdp[i + j] += mod;
				int p = po[i] * dp[v][j] % mod * j % mod * INV[i + j] % mod;
				// cout << "\t" << p * 24 % mod << "/24 chance to " << u << "=>" << v << " heavy when " << v << "\'s length=" << j << " outer length sum=" << i << endl;
				dp[u][j + 1] += p;
				ans += sz[v] * p;
				ans %= mod;
			}
		}
	}
	for (int i = 1; i <= h[u]; i++) {
		dp[u][i] %= mod;
	}
	// adebugf(dp[u], 0, h[u]);
}
signed main() {
	for (int i = 1; i <= 5000; i++) {
		INV[i] = inv(i);
	}
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> C >> T;
	while (T--) {
		cin >> n;
		for (int i = 1, u, v; i < n; i++) {
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1, 0);
		// cout << "ans=" << ans * 24 % mod << "/24" << endl;
		int ansans = 0;
		for (int i = 1; i <= n; i++) {
			ansans += dep[i] - 1;
		}
		// cout << "totdep = " << ansans << endl;
		ansans -= ans;
		ansans %= mod;
		if (ansans < 0) ansans += mod;
		cout << ansans << endl;
		for (int i = 1; i <= n; i++) {
			for (int j = 0; j <= h[i]; j++) {
				dp[i][j] = 0;
			}
			e[i].clear();
		}
		ans = 0;
		// tmp_dp[5005], ttdp[5005], po[5005], dep[5005], sz[5005], h[5005]
		memset(tmp_dp, 0, sizeof(tmp_dp));
		memset(ttdp, 0, sizeof(ttdp));
		memset(po, 0, sizeof(po));
		memset(dep, 0, sizeof(dep));
		memset(sz, 0, sizeof(sz));
		memset(h, 0, sizeof(h));
	}
	return 0;
}

/*

recollector?
recallector?
recallactor?
文艺汇演？

游记：
0:10 想出 T1 一大托的做法。
1:忘了 写完
1:30 调过全部大样例，瓶颈带一个逆元的 log，希望别卡别卡别卡

*/
