#include <bits/stdc++.h>
#define ll int
#define LL long long
#define uLL unsigned LL
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
using namespace std;
const ll maxn = 3010, mod = 998244353, inf = 1e9 + 5;
template <class T1, class T2> void add(T1 &x, const T2 y) { x = x + y >= mod? x + y - mod : x + y; }
template <class T1, class T2> void sub(T1 &x, const T2 y) { x = x < y? x + mod - y : x - y; }
template <class T1, class T2> void chkmin(T1 &x, const T2 y) { x = x < y? x : y; }
template <class T>
void rd(T &x) {
	char ch; bool f = 0;
	while(!isdigit(ch = getchar()))
		if(ch == '-') f = 1;
	x = ch - '0';
	while(isdigit(ch = getchar()))
		x = (x << 1) + (x << 3) + ch - '0';
	if(f) x = -x;
}

ll _, T, n, m, a[maxn], b[maxn];

//namespace Naive {
//	ll dp[1 << 15][18], jc[1 << 15][18][3];
//	void print(ll S, ll i) {
//		if(S == (1 << n - 1) - 1) return;
//		ll T = jc[S][i][0], j = jc[S][i][1], op = jc[S][i][2];
//		print(T, j);
//		printf("%d ", op);
//	}
//	void solve() {
//		memset(dp, 0, sizeof dp);
//		for(ll i = 1; i <= n; i++) a[i + n] = a[i];
//		dp[(1 << n - 1) - 1][1] = 1;
//		for(ll S = (1 << n - 1) - 1; S; S--) {
//			ll u = 1, v = n;
//			while(u < n && !(S & (1 << u - 1))) ++u;
//			++u;
//			while(u < n && !(S & (1 << u - 1))) ++u;
//			while(v > 1 && !(S & (1 << v - 2))) --v;
//			--v;
//			while(v > 1 && !(S & (1 << v - 2))) --v;
//			for(ll i = 1; i <= n; i++) {
//				if(!dp[S][i]) continue;
//				ll k = (i + u) % n + 1, T = (S >> u) | (1 << n - u);
//				dp[T][k] = 1, jc[T][k][0] = S, jc[T][k][1] = i, jc[T][k][2] = 1;
//				k = (i - (n - v + 1) - 1 + n) % n + 1, T = S;
//				T &= (1 << v - 1) - 1;
//				T <<= n - v + 1, T |= 1 << n - v;
//				dp[T][k] = 1, jc[T][k][0] = S, jc[T][k][1] = i, jc[T][k][2] = 2;
//			}
//		}
//		for(ll S = 0; S < (1 << n - 1); S++)
//			if(__builtin_popcount(S) == m - 1)
//				for(ll i = 1; i <= n; i++) {
//					ll w = 0, k = 0, flg = 1;
//					for(ll j = 0; j < n - 1; j++) {
//						w ^= a[i + j];
//						if(S & (1 << j)) {
//							if(b[++k] != w) {
//								flg = 0;
//								break;
//							} w = 0;
//						}
//					}
//					if(b[++k] == w && flg) {
//						put("Yes"), print(S, i);
//						puts(""); return;
//					}
//				}
//		puts("No");
//	}
//}

ll h[255][255][255][2];
struct Data {
	ll x, y, z, op, u;
} jc[255][255][255][2];

void print(ll i, ll j, ll k, ll u) {
//	cerr << i << ' ' << j << ' ' << k << ' ' << u << '\n';
	if(i + j + k == 2) return;
	ll x = jc[i][j][k][u].x, y = jc[i][j][k][u].y, z = jc[i][j][k][u].z,
	 op = jc[i][j][k][u].op, v = jc[i][j][k][u].u;
	printf("%d ", op);
	print(x, y, z, v);
}

namespace subB {
	ll f[255][255][2], jc[255][255][2], g[255][255], jcg[255][255], suf[255];
	vector <ll> A, B;
	void print(ll i, ll j, ll u) {
		if(i + j == 1) return;
		ll x = i, y = j;
		if(u) A.pb(jc[i][j][u] + 1);
		else B.pb(jc[i][j][u] + 1);
		if(jc[i][j][u] == 0) x -= 2, ++y;
		else y -= 2, ++x;
		print(x, y, u && (j > 0));
	}
	void solve() {
		f[0][1][0] = 1;
		for(ll s = 2; s <= n; s++)
			for(ll i = 0; i <= s; i++) {
				ll j = s - i;
				f[i][j][0] = f[i][j][1] = 0;
				if(i > 1) {
					if(f[i - 2][j + 1][0]) f[i][j][0] = 1, jc[i][j][0] = 0;
					if(f[i - 2][j + 1][1]) f[i][j][1] = 1, jc[i][j][1] = 1;
				}
				if(j > 1) {
					if(f[i + 1][j - 2][0]) f[i][j][0] = 1, jc[i][j][0] = 1;
					if(f[i + 1][j - 2][j > 2]) f[i][j][1] = 1, jc[i][j][1] = 1;
				}
			}
		ll p = 1;
		while(p < m && b[p + 1] == a[p + 1]) ++p;
		if(n == m) {
			if(p == n) puts("Yes\n");
			else puts("No");
			return;
		}
		suf[n + 1] = 0;
		for(ll i = n; i; i--) suf[i] = suf[i + 1] ^ a[i];
		g[n + 1][0] = 1;
		for(ll i = 1; i <= n; i++) g[n + 1][i] = 0;
		for(ll i = n; i; i--) {
			memset(g[i], 0, sizeof g[i]);
			for(ll j = 1; j <= n - i + 1 && j <= m; j++) {
				for(ll k = i; k <= n; k++)
					if(g[k + 1][j - 1] && f[0][j - i + 1][1]
					 && (suf[i] ^ suf[k + 1]) == b[m - j + 1])
						g[i][j] = 1, jcg[i][j] = k;
			}
		}
		vector <ll> S, T;
		for(ll i = 4; i <= p + 1 && i <= m; i++)
			for(ll j = i + 1; j <= n; j++)
				if((suf[i] ^ suf[j + 1]) == b[i] && f[0][j - i + 1][0] && g[j + 1][m - i]) {
					vector <ll> d;
					ll x = j + 1, y = m - i;
					while(y) {
						d.pb(x);
						x = jcg[x][y] + 1, --y;
					} d.pb(n + 1);
					reverse(d.begin(), d.end());
					for(ll k = 0; k + 1 < d.size(); k++) {
						A.clear(), B.clear();
						print(0, d[k + 1] - d[k], 1);
						for(ll x: A) S.pb(x);
						reverse(B.begin(), B.end());
						for(ll x: B) T.pb(x);
					}
					if(!T.empty()) reverse(T.begin(), T.end());
					puts("Yes");
					for(ll x: S) printf("%d ", x);
					B.clear(), print(0, j - i + 1, 0);
					for(ll x: B) printf("%d ", x);
					for(ll x: T) printf("%d ", x);
					return;
				}
		puts("No");
	}
}

void solve() {
	rd(n), rd(m);
	for(ll i = 1; i <= n; i++) rd(a[i]);
	for(ll i = 1; i <= m; i++) rd(b[i]);
	if(m == 1) {
		ll s = 0;
		for(ll i = 1; i <= m; i++) s ^= a[i];
		if(s == b[1]) {
			puts("Yes");
			for(ll i = 1; i < n; i++) printf("1 ");
			puts("");
		} else puts("No");
		return;
	}
	if(m == 2) {
		memset(h, 0, sizeof h);
		h[0][1][1][0] = h[1][0][1][1] = 1;
		for(ll s = 3; s <= n; s++) {
			for(ll i = 0; i < s; i++)
				for(ll j = (i == 0); i + j < s; j++) {
					for(ll u = 0; u < 2; u++) {
						ll k = s - i - j;
						h[i][j][k][u] = 0;
						if(i > 1 && h[i - 2][j + 1][k][u]) {
							h[i][j][k][u] = 1;
							jc[i][j][k][u] = (Data) {i - 2, j + 1, k, 1, u};
						}
						if(j > 1 && h[i + 1][j - 2][k][u]) {
							h[i][j][k][u] = 1;
							jc[i][j][k][u] = (Data) {i + 1, j - 2, k, 2, u};
						}
						if(!i && k > 1 && h[k - 2][1][j][u ^ 1]) {
							h[i][j][k][u] = 1;
							jc[i][j][k][u] = (Data) {k - 2, 1, j, 1, u ^ 1};
						}
						if(!j && k > 1 && h[1][k - 2][i][u ^ 1]) {
							h[i][j][k][u] = 1;
							jc[i][j][k][u] = (Data) {1, k - 2, i, 2, u ^ 1};
						}
					}
				}
		}
		for(ll i = 1; i <= n; i++) a[i] ^= a[i - 1];
		for(ll i = 1; i <= n; i++)
			for(ll j = i; j <= n; j++) {
				if((a[j] ^ a[i - 1]) == b[1] && (a[n] ^ a[j] ^ a[i - 1]) == b[2]
				 && h[i - 1][n - j][j - i + 1][0]) {
					puts("Yes");
					print(i - 1, n - j, j - i + 1, 0);
					puts(""); return;
				}
				if((a[j] ^ a[i - 1]) == b[2] && (a[n] ^ a[j] ^ a[i - 1]) == b[1]
				 && h[i - 1][n - j][j - i + 1][1]) {
					puts("Yes");
					print(i - 1, n - j, j - i + 1, 1);
					puts(""); return;
				}
			}
		puts("No"); return;
	}
	if(_ >= 7 && _ <= 11) subB::solve();
//	if(_ <= 2) Naive::solve();
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	rd(_), rd(T); while(T--) solve();
	return 0;
}
