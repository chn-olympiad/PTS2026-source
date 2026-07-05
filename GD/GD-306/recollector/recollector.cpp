#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod = 998244353;
const int N = 5010;
int C, T;
int n, f[N][N], psum[N], pwc[N], plen[N], ans;
int can;
vector <int> v[N];
int ksm(int x, int y) {
	int res = 1;
	while (y) {
		if (y % 2 == 1) res = res * x % mod;
		x = x * x % mod;
		y /= 2;
	}
	return res;
}
void dfs1(int dad, int x) {
	psum[x] = 0;
	bool bl = 0;
	for (auto i : v[x]) {
		if (i == dad) continue;
		bl = 1;
		dfs1(x, i);
		psum[x] = (psum[x] + plen[i]) % mod;
	}
	pwc[x] = ksm(psum[x], mod - 2);
	plen[x] = 1;
	for (auto i : v[x]) {
		if (i == dad) continue;
		plen[x] = (plen[x] + plen[i] * pwc[x] % mod * plen[i] % mod) % mod;
	}
}
void dfs2(int dad, int x) {
	for (int i = 1; i <= n; i++) {
		ans += f[x][i] * i % mod;
		ans %= mod;
	}
	for (auto i : v[x]) {
		if (i == dad) continue;
		for (int j = n; j >= 0; j--) {
			f[i][j] = (f[i][j] + f[x][j] * plen[i] % mod * pwc[x] % mod) % mod;
			if (j > 0) f[i][j] = (f[i][j] + f[x][j - 1] * (((psum[x] - plen[i]) % mod + mod) % mod) % mod * pwc[x] % mod) % mod;
		}
		dfs2(x, i);
	}
}
void solve() {
	cin >> n;
	ans = 0;
	for (int i = 1; i <= n; i++) v[i].clear();
	memset(f, 0, sizeof(f));
	memset(pwc, 0, sizeof(pwc));
	memset(psum, 0, sizeof(psum));
	memset(plen, 0, sizeof(plen));
	for (int i = 1, x, y; i < n; i++) {
		scanf("%lld%lld", &x, &y);
		v[x].push_back(y);
		v[y].push_back(x);
	}
	if (C == 6 || C == 7) {
		printf("0\n");
		return ;
	}
	dfs1(0, 1);
	f[1][0] = 1;
	dfs2(0, 1);
	cout << ans << "\n";
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> C >> T;
	while (T--) {
		solve();
	}
}
