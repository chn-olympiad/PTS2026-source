#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define repr(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define perr(i, a, b) for (int i = (a); i > (b); --i)
template <class T1, class T2> inline void ckmx(T1 &a, T2 b) { (a < b) && (a = b); }
template <class T1, class T2> inline void ckmn(T1 &a, T2 b) { (a > b) && (a = b); }
typedef long long ll;
typedef unsigned int us;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef vector <int> vi;
#define fi first
#define se second

const int mod = 998244353, N = 5005;

int n, u, v;
vi T[N]; 
int siz[N];
int f[N];
int lp[N][N];
int iv[N];
int buc1[N];
int tmp1[N], tmp2[N], tmp3[N];

template <class T> inline void rd(T &a, int c = 0) {
	while (!isdigit(c = getchar()));
	for (a = 0; isdigit(c); c = getchar()) a = (a << 3) + (a << 1) + (c ^ 48);
}
template <class T> void wrt(T x) {
	if (x > 9) wrt(x / 10);
	putchar(x % 10 ^ 48);
}
inline void ad(int &a, ll b) {
	a = (a + b % mod + mod) % mod;
}
inline void da(int &a, ll b) {
	a = (a - b % mod + mod) % mod;
}
int qpw(int a, int b) {
	int R = 1;
	for (; b; b >>= 1) {
		if (b & 1) R = 1ll * R * a % mod;
		a = 1ll * a * a % mod;
	}
	return R;
}
void dfs(int u, int fa) {
	siz[u] = 1;
	for (auto v : T[u]) {
		if (v == fa) continue;
		dfs(v, u);
		siz[u] += siz[v];
	}
	if (siz[u] == 1) {
		lp[u][1] = 1;
		return;
	}
	memset(buc1, 0, sizeof(buc1)), buc1[0] = 1;
	int c = 1;
	for (auto v : T[u]) {
		if (v == fa) continue;
		memset(tmp1, 0, sizeof(tmp1));
		rep(i, 0, c) rep(j, 0, siz[v]) ad(tmp1[i + j], 1ll * buc1[i] * lp[v][j]);
		c += siz[v];
		swap(tmp1, buc1); 
	}
	for (auto v : T[u]) {
		if (v == fa) continue;
		memset(tmp1, 0, sizeof(tmp1));
		memset(tmp2, 0, sizeof(tmp2));
		memset(tmp3, 0, sizeof(tmp3)); 
		int lz = 0; while (!lp[v][lz]) lz++;
		rep(i, lz, siz[u]) tmp1[i - lz] = buc1[i];
		rep(i, lz, siz[v]) tmp2[i - lz] = lp[v][i];
		int inv = qpw(tmp2[0], mod - 2);
		rep(i, 0, siz[u] - siz[v]) {
			tmp3[i] = tmp1[i];
			rep(j, max(0, i - siz[v]), i - 1) da(tmp3[i], 1ll * tmp3[j] * tmp2[i - j]);
			tmp3[i] = 1ll * tmp3[i] * inv % mod;
		}
//		cout << "! " << v << " "  << lz << endl;
//		rep(i, 0, siz[u]) cout << tmp1[i] <<" "; cout << endl;
//		rep(i, 0, siz[u]) cout << tmp2[i] <<" "; cout << endl;
//		rep(i, 0, siz[u]) cout << tmp3[i] <<" "; cout << endl;
		rep(i, 0, siz[v]) {
			rep(j, 0, siz[u] - siz[v]) {
				ad(lp[u][i + 1], 1ll * i * iv[i + j] % mod * lp[v][i] % mod * tmp3[j]);
				ad(f[v], 1ll * i * iv[i + j] % mod * lp[v][i] % mod * tmp3[j]);
			}
		}
		f[v] = (1 - f[v] + mod) % mod;
	}
//	cout << u << " " << siz[u] << endl;
//	rep(i, 1, siz[u]) cout << " " << lp[u][i]; cout << endl;
}
void dfs2(int u, int fa) {
	ad(f[u], f[fa]);
	for (auto v : T[u]) if (v != fa) dfs2(v, u);
}
void solve() {
	rd(n);
	rep(i, 0, n) rep(j, 0, n) lp[i][j] = 0; 
	rep(i, 0, n) f[i] = 0;
	iv[1] = 1; rep(i, 2, n) iv[i] = 1ll * (mod - mod / i) * iv[mod % i] % mod;
	rep(i, 1, n) T[i].clear();
	repr(i, 1, n) rd(u), rd(v), T[u].push_back(v), T[v].push_back(u);
	dfs(1, 0);
	dfs2(1, 0);
	int ans = 0;
	rep(i, 1, n) ad(ans, f[i]);
	wrt(ans), putchar(10);
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int t;
	rd(t), rd(t);
	while (t--) solve();
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/

