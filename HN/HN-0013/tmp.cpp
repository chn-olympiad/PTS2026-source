#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
vector<int> v[5005];
int c, t, n, ans, siz[5005], f[5005][5005], tmp[5005], dp[5005];
inline void add(int &x, int v) {
	(x += v) >= mod ? (x -= mod) : 0;
	return;
}
int fpow(int x, int y) {
	int s = 1;
	while(y) {
		if(y & 1)
			s = 1ll * s * x % mod;
		x = 1ll * x * x % mod, y >>= 1;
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
	for(int p : v[x])
		if(p ^ fa) {
			int sz = tmp[0] = 1;
			for(int i : v[x])
				if((i ^ fa) && (i ^ p)) {
					for(int j = siz[i] + sz; ~j; j--)
						dp[j] = 0;
					for(int j = 0; j <= sz; j++)
						for(int k = 0; k <= siz[i]; k++)
							dp[j + k] = (dp[j + k] + 1ll * tmp[j] * f[i][k]) % mod;
					sz += siz[i];
					for(int j = 0; j <= sz; j++)
						tmp[j] = dp[j];
				}
			for(int i = 0; i <= siz[p]; i++)
				for(int j = 0; j <= sz; j++) {
					f[x][i + 1] = (f[x][i + 1] + 1ll * f[p][i] * tmp[j] % mod * i % mod * fpow(i + j, mod - 2)) % mod;
				}
			for(int i = 0; i <= sz; i++)
				tmp[i] = 0;
		}
	for(int i = 0; i <= siz[x]; i++)
		ans = (ans + (mod - 1ll) * i % mod * fpow(i + j, mod - 2) % mod * siz[p] % mod * f[p][i] % mod * tmp[j]) % mod;
	return;
}
int main() {
	freopen("test.in", "r", stdin);
	freopen("test.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> t;
	while(t--) {
		cin >> n, ans = 0;
		for(int i = 1, x, y; i < n; i++)
			cin >> x >> y, v[x].push_back(y), v[y].push_back(x);
		dfs(1, 0);
		for(int i = 2; i <= n; i++)
			add(ans, siz[i]);
		cout << ans << '\n';
		for(int i = 0; i <= n; v[i++].clear())
			for(int j = 0; j <= n; j++)
				f[i][j] = 0;
	}
	return 0;
}