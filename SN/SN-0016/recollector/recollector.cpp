// SN-0016 chenquanlin xi'an gaoxindiyizhongxue
#include <bits/stdc++.h>
using namespace std;
const int N = 5005, mod = 998244353;
int qpow(int x, int y) {
	int ans = 1;
	while (y) {
		if (y & 1) ans = 1ll * ans * x % mod;
		x = 1ll * x * x % mod;
		y >>= 1;
	}
	return ans;
}
inline void add(int &x, int y) {
	x = x + y >= mod ? x + y - mod : x + y;
}
int inv[N];
int C, T;
int n;
vector<int>v[N];
int dp[N][N];
int siz[N], len[N];
int pre[N][N], suf[N][N];
int ans;
void dfs(int x, int fa) {
	siz[x] = 1;
	vector<int>son, sl, sr;
	son.push_back(0);
	int ls = 1;
	for (int y : v[x]) {
		if (y == fa) continue;
		son.push_back(y);
		dfs(y, x);
		siz[x] += siz[y];
		len[x] = max(len[x], len[y]);
		ls += len[y];
	}
	++len[x];
	son.push_back(0);
	int l = son.size();
	pre[0][0] = 1;
	sl.resize(l + 2), sr.resize(l + 2);
	sl[0] = 0;
	for (int i = 1, s = 0; i + 1 < l; i++) {
		int y = son[i];
		for (int j = 0; j <= s; j++)
			for (int k = 0; k <= len[y]; k++)
				add(pre[i][j + k], 1ll * pre[i - 1][j] * dp[y][k] % mod);
		s += len[y];
		sl[i] = s;
	}
	suf[l - 1][0] = 1;
	sr[l - 1] = 0;
	for (int i = l - 2, s = 0; i; --i) {
		int y = son[i];
		for (int j = 0; j <= s; j++)
			for (int k = 0; k <= len[y]; k++)
				add(suf[i][j + k], 1ll * suf[i + 1][j] * dp[y][k] % mod);
		s += len[y];
		sr[i] = s;
	}
	for (int i = 1; i + 1 < l; i++) {
		int y = son[i], sm = 0;
		vector<int>f(siz[x] + 2);
		for (int j = 0; j <= sl[i - 1]; j++)
			for (int k = 0; k <= sr[i + 1]; k++)
				add(f[j + k], 1ll * pre[i - 1][j] * suf[i + 1][k] % mod);
		for (int k = 1; k <= len[y]; k++)
			for (int j = 0; j <= ls - len[y]; j++) {
				int tmp = 1ll * f[j] * dp[y][k] % mod * k % mod * inv[j + k] % mod;
				add(dp[x][k + 1], tmp);
				add(sm, tmp);
			}
		sm = (mod + 1 - sm) % mod;
		add(ans, 1ll * sm * siz[y] % mod);
	}
	if (son.size() == 2) dp[x][1] = 1;
	for (int i = 0; i < l; i++)
		for (int j = 0; j <= sl[i]; j++)
			pre[i][j] = 0;
	for (int i = 0; i < l; i++)
		for (int j = 0; j <= sr[i]; j++)
			suf[i][j] = 0;
}

void solve() {
	cin >> n;
	for (int i = 1, x, y; i < n; i++) {
		cin >> x >> y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	dfs(1, 0);
	cout << ans << '\n';
	memset(dp, 0, sizeof dp);
	ans = 0;
	for (int i = 1; i <= n; i++) v[i].clear(), len[i] = 0;
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	for (int i = 1; i < N; i++) inv[i] = qpow(i, mod - 2);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> C >> T;
	while (T--) solve();
	return 0;
}
