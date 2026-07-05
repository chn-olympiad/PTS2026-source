/*
	author: WilliamFranklin
	AFOed on 2026/3/8
*/
#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
typedef unsigned long long ull;
const int N = 5005, mod = 998244353;
int n, h[N], e[N * 2], ne[N * 2], idx;
ull f[N][N], g[N], temp[N], temp1[N];
int mdep[N], sz[N], dep[N], mmdep[N];
ull in[N];
ull ans;
void add(int a, int b) {
	e[idx] = b, ne[idx] = h[a], h[a] = idx++;
}
ull quickpow(ull a, int b, int mod) {
	ull res = 1;
	while (b) {
		if (b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}
void Add(ull &x, ull y) {
	x += y;
	if (x >= mod) x -= mod;
}
void dfs(int x, int fa) {
	int scnt = 0;
	sz[x] = 1, mdep[x] = 1, dep[x] = dep[fa] + 1;
	mmdep[x] = 0x3f3f3f3f;
	for (int i = h[x]; ~i; i = ne[i]) {
		int j = e[i];
		if (j == fa) continue;
		scnt++;
		dfs(j, x);
		mdep[x] = max(mdep[j] + 1, mdep[x]);
		mmdep[x] = min(mmdep[x], mmdep[j] + 1);
		sz[x] += sz[j]; 
	}
	if (scnt == 0) {
		mmdep[x] = 1;
		f[x][1] = 1;
		return;
	}
	int now = 0, nowl = 0;
	temp1[0] = 1;
	for (int i = h[x]; ~i; i = ne[i]) {
		int j = e[i];
		if (j == fa) continue;
		int noww = now, nowwl = nowl;
		For(i, nowwl, noww) g[i] = temp1[i];
		for (int ii = ne[i]; ~ii; ii = ne[ii]) {
			int jj = e[ii];
			if (jj == fa) continue;
			For(k, nowwl + mmdep[jj], noww + mdep[jj]) temp[k] = 0;
			For(k, nowwl, noww) if (g[k]) For(l, mmdep[jj], mdep[jj]) Add(temp[k + l], g[k] * f[jj][l] % mod);
			noww += mdep[jj], nowwl += mmdep[jj];
			For(k, nowwl, noww) g[k] = temp[k];
		}
		For(k, nowwl, noww) {
			if (!g[k]) continue;
			For(l, mmdep[j], mdep[j]) {
				if (!f[j][l]) continue; 
				ull now = g[k] * f[j][l] % mod * in[k + l] % mod * l % mod;
				Add(f[x][l + 1], now), Add(ans, mod - now * sz[j] % mod);
			}
		}
		For(k, nowl + mmdep[j], now + mdep[j]) temp[k] = 0;
		For(k, nowl, now) if (temp1[k]) For(l, mmdep[j], mdep[j]) if (f[j][l]) Add(temp[k + l], temp1[k] * f[j][l] % mod);
		now += mdep[j], nowl += mmdep[j];
		For(k, nowl, now) temp1[k] = temp[k];
	}
	For(k, 0, now) temp1[k] = 0;
}
int main() {
	assert(freopen("recollector.in", "r", stdin));
	assert(freopen("recollector.out", "w", stdout));
	cin.tie(nullptr)->sync_with_stdio(false);
	For(i, 1, N - 1) in[i] = quickpow(i, mod - 2, mod);
	int Id = 0, T = 1;
	cin >> Id >> T;
	while (T--) {
		ans = 0;
		cin >> n;
		For(i, 1, n) h[i] = -1;
		idx = 0;
		For(i, 1, n - 1) {
			int a, b;
			cin >> a >> b;
			add(a, b), add(b, a);
		}
		For(i, 1, n) For(j, 0, n) f[i][j] = 0;
		dfs(1, 0);
		For(i, 1, n) Add(ans, dep[i] - 1);
//		For(i, 1, n) cout << dep[i] << ' ';
//		cout << '\n';
//		For(i, 1, n) cout << mdep[i] << ' ';
//		cout << '\n';
//		For(i, 1, n) cout << sz[i] << ' ';
//		cout << '\n'; 
//		cout << '\n';
//		For(i, 1, n) {
//			For(j, 1, mdep[i]) cout << f[i][j] << ' ';
//			cout << '\n';
//		}
		cout << ans << '\n';
	}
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
*/
