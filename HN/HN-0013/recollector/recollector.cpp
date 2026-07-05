#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
vector<int> v[5005];
int c, t, n, ans, inv[5005], siz[5005], f[5005][5005], tmp[5005], dp[5005], g[5005];
inline void add(int &x, int v) {
	(x += v) >= mod ? (x -= mod) : 0;
	return;
}
int fpow(int x, int y) {
	int s = 1;
	while(y) {
		if(y & 1)
			s = 1ull * s * x % mod;
		x = 1ull * x * x % mod, y >>= 1;
	}
	return s;
}
void dfs(int x, int fa) {
	int cnt = 0;
	siz[x] = 1;
	for(int i : v[x])
		if(i ^ fa)
			cnt++, dfs(i, x), siz[x] += siz[i];
	if(!cnt) {
		f[x][1] = 1;
		return;
	}
	fill(tmp, tmp + siz[x] + 1, 0);
	int sz = tmp[0] = 1;
	for(int i : v[x])
		if(i ^ fa) {
			for(int j = siz[i] + sz; ~j; j--)
				dp[j] = 0;
			for(int j = 0; j <= sz; j++)
				for(int k = 0; k <= siz[i]; k++)
					dp[j + k] = (dp[j + k] + 1ull * tmp[j] * f[i][k]) % mod;
			sz += siz[i];
			for(int j = 0; j <= sz; j++)
				tmp[j] = dp[j];
		}
	for(int p : v[x])
		if(p ^ fa) {
			for(int i = 0; i <= siz[x]; i++)
				dp[i] = tmp[i];
			int pos = 0;
			for(int i = 0; i <= siz[p]; i++)
				if(f[p][i]) {
					pos = i;
					break;
				}
			for(int i = 0; i <= siz[x] - siz[p]; i++) {
				g[i] = 1ull * dp[i + pos] * fpow(f[p][pos], mod - 2) % mod;
				for(int j = 0; j <= siz[p]; j++)
					dp[i + j] = (dp[i + j] + (mod - 1ull) * f[p][j] % mod * g[i]) % mod;
			}
			for(int i = 0; i <= siz[p]; i++)
				for(int j = 0; j <= siz[x] - siz[p]; j++) {
					int tmp = 1ull * f[p][i] * i % mod * inv[i + j] % mod * g[j] % mod;
					add(f[x][i + 1], tmp);
					ans = (ans + 1ull * tmp * siz[p]) % mod;
				}
		}
	return;
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> t;
	while(t--) {
		cin >> n, ans = 0;
		for(int i = 1; i <= n; i++)
			inv[i] = fpow(i, mod - 2);
		for(int i = 1, x, y; i < n; i++)
			cin >> x >> y, v[x].push_back(y), v[y].push_back(x);
		dfs(1, 0), ans = (mod - ans) % mod;
		for(int i = 2; i <= n; i++)
			add(ans, siz[i]);
		cout << ans << '\n';
		for(int i = 0; i <= n; v[i++].clear())
			for(int j = 0; j <= n; j++)
				f[i][j] = 0;
	}
	return 0;
}