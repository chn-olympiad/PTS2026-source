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

ll _, T, n, k, t, z[maxn], d[maxn], c[maxn], s[maxn], w[maxn], tw[maxn], ts[maxn];
ll f[maxn][210][79][2], ans, res[4];
short jc[maxn][310][79][2][4];
bool eu[maxn][310][79][2];
char str[maxn];

void upd(ll x, ll y, ll z, ll w, ll c, ll p, ll q, ll r, ll s, ll op) {
	if(f[x][y][z][w] > c) {
		f[x][y][z][w] = c;
		jc[x][y][z][w][0] = p;
		jc[x][y][z][w][1] = q;
		jc[x][y][z][w][2] = r;
		jc[x][y][z][w][3] = op;
		eu[x][y][z][w] = s;
	}
}

void print(ll i, ll j, ll r, ll u) {
	if(i + j + r + u == 0) return;
	ll x = jc[i][j][r][u][0], y = jc[i][j][r][u][1],
	 z = jc[i][j][r][u][2], w = eu[i][j][r][u], op = jc[i][j][r][u][3];
	print(x, y, z, w);
	if(op == 0) putchar(str[j]);
	else if(y < n) putchar('0' + '1' - str[y + 1]);
}

void solve() {
	rd(n), rd(k), scanf("%s", str + 1);
	t = 0, ans = inf;
	while((t + 1) * (t + 2) <= k * 2) ++t; 
	z[1] = n;
	for(ll i = 2, j = 0; i <= n; i++) {
		z[i] = 0;
		if(j + z[j] > i) z[i] = min(j + z[j] - i, z[i - j + 1]);
		while(str[z[i] + i] == str[z[i] + 1]) ++z[i];
		if(i + z[i] > j + z[j]) j = i;
	}
	d[0] = 1;
	for(ll i = 1; i < n; i++) {
		d[i] = i + 1, s[i] = c[i] = w[i] = 0;
		char ch = '0' + '1' - str[i + 1];
		for(ll j = 1; j <= i; j++)
			if(z[j + 1] >= i - j && ch == str[i - j + 1]) {
				d[i] = j;
				break;
			}
		for(ll j = 1; j < d[i]; j++) {
			ll k = min(z[j + 1], i - j);
			w[i] += k;
			if(str[k + 1] == '1') s[i] += i - j - k + 1, ++c[i];
		}
		tw[i] = ts[i] = 0;
		for(ll j = 1; j < i; j++) {
			tw[i] += min(i - j, z[j + 1]);
			if(z[j + 1] < i - j && str[z[j + 1] + 1] == '1')
				ts[i] += i - j - z[j + 1];
		}
	}
	d[n] = n, w[n] = s[n] = c[n] = 0;
	for(ll i = 1; i < n; i++)
		if(z[i + 1] >= n - i) {
			d[n] = i;
			break;
		}
	for(ll i = 1; i < d[n]; i++) {
		ll k = z[i + 1];
		w[n] += k;
		if(str[k + 1] == '1') s[n] += n - i - k, ++c[n];
	}
	tw[n] = ts[n] = 0;
	for(ll i = 1; i < n; i++) {
		tw[n] += z[i + 1];
		if(z[i + 1] < n - i && str[z[i + 1] + 1] == '1') ts[n] += n - i - z[i + 1];
	}
	memset(f, 0x3f, sizeof f), f[0][0][0][0] = 0;
	for(ll i = 0; i <= k; i++) {
		for(ll j = 0; j <= n; j++) {
			for(ll r = 0; r <= t; r++)
				for(ll u = 0; u < 2; u++)
					if(f[i][j][r][u] < (inf >> 1)) {
//						if(i == 3 && j == 2 && r == 1 && u == 0)
//							puts("RC");
						if(j < n && i + r <= k) upd(i + r, j + 1, r, u | (j == n - 1), f[i][j][r][u] + 1, i, j, r, u, 0);
						// not the end
						if(j == n) {
							if(i + n - 1 + w[n] + s[n] <= k) {
								ll x = d[n];
								upd(i + n - 1 + w[n] + s[n], n - x, r + c[n], u, f[i][j][r][u], i, j, r, u, 1);
								if(n == 1) {
									chkmin(f[i + r][1][r][u], f[i][j][r][u] + 1);
									if(i + r <= k) upd(i + r, 1, r, u, f[i][j][r][u] + 1, i, 0, r, u, 0);
									ll e = r + (str[1] == '1');
									if(i + e <= k) chkmin(f[i + e][0][e][u], f[i][j][r][u] + 1);
									upd(i + e, 0, e, u, f[i][j][r][u] + 1, i, 0, r, u, 1);
								}
							}
						} else if(i + j + w[j] + r + (str[j + 1] - '0') + s[j] <= k) {
							ll x = d[j], e = r + (str[j + 1] == '1');
							upd(i + j + w[j] + e + s[j], j - x + 1, e + c[j], u, f[i][j][r][u] + 1, i, j, r, u, 1);
						}
						// at the end
						if(u && i + min(j, n - 1) + tw[j] + ts[j] == k && f[i][j][r][u] < ans) {
							ans = f[i][j][r][u];
							res[0] = i, res[1] = j, res[2] = r, res[3] = u;
						}
					}
		}
	}
	if(ans == inf) puts("Impossible");
	else print(res[0], res[1], res[2], res[3]), puts("");
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	rd(_), rd(T); while(T--) solve();
	return 0;
}
