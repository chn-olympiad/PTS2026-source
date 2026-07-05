#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define repr(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define perr(i, a, b) for (int i = (a); i > (b); --i)
template <class T1, class T2> inline void ckmx(T1 &a, T2 b) { (a < b) && (a = b, 0); }
template <class T1, class T2> inline void ckmn(T1 &a, T2 b) { (a > b) && (a = b, 0); }
typedef long long ll;
typedef unsigned int us;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef vector <int> vi;
#define fi first
#define se second

int n, k;
char s[205];

template <class T> inline void rd(T &a, int c = 0) {
	while (!isdigit(c = getchar()));
	for (a = 0; isdigit(c); c = getchar()) a = (a << 3) + (a << 1) + (c ^ 48);
}
template <class T> void wrt(T x) {
	if (x > 9) wrt(x / 10);
	putchar(x % 10 ^ 48);
}
void sol1() {
	int num = 0;
	per(i, n, 1) num = num * 2 + s[i] - '0';
	rep(len, 1, 15) {
		for (int i = 0; i < (1 << len); i++) {
			int ct = 0, chk = 0;
			repr(l, 0, len) {
				repr(r, l, len) {
					int j = (i >> l) & (1 << r - l + 1) - 1;
//					if (len == 6 && i == 6) cout << l << " " << r << " " << j << " " << num << " " << (num & ((num ^ j) & -(num ^ j))) << endl;
					if (num & ((num ^ j) & -(num ^ j)) || num == j && r - l + 1 < n) ct++;
					if (j == num) chk++;
				}
			}
			if (ct == k && chk) {
//				cout << len << "   " << i << endl;
				repr(j, 0, len) cout << (i >> j & 1);
				cout << endl;
				return; 
			}
		}
	}
	puts("Impossible");
}
int bag[3005][3005], pth[3005][3005];
vi as;
void dfs(int i, int b) {
//	cout << i << " " << b << " " << pth[i][b] << endl;
	if (!i) return;
	int v, w = i + 1;
	if (i < n) v = i * (i + 1) / 2;
	else v = n * (n - 1) / 2 + (i - n + 1) * (n - 1);
	if (pth[i][b]) {
		as.push_back(1);
		rep(j, 1, i) as.push_back(0);
		dfs(i, b - v);
	} else dfs(i - 1, b);
}
void sol2() {
	if (n * (n + 1) / 2  - 1 > k) {
		puts("Impossible");
		return;
	}
	if (n * (n + 1) / 2 - 1 == k) {
		cout << s + 1 << endl;
		return;
	}
	memset(bag, 0x3f, sizeof(bag));
	bag[0][0] = 0;
	pair <int, pii> ans = {1100000, {0, 0}};
	for (int i = 1; i <= 3000; i++) {
		int v, w = i + 1;
		if (i < n) v = i * (i + 1) / 2;
		else v = n * (n - 1) / 2 + (i - n + 1) * (n - 1);
		rep(j, 0, 3000) bag[i][j] = bag[i - 1][j], pth[i][j] = 0;
		rep(j, v, 3000) {
			if (bag[i][j] > bag[i][j - v] + w) {
				bag[i][j] = bag[i][j - v] + w;
				pth[i][j] = 1;
			}
		}
		if (i >= n && v <= k) ckmn(ans, pair <int, pii>{bag[i][k - v] + w, {i, k}});
	}
	int a = ans.se.fi, b = ans.se.se;
	rep(i, 1, a) cout << 0;
	int v, w = a + 1;
	if (a < n) v = a * (a + 1) / 2;
	else v = n * (n - 1) / 2 + (a - n + 1) * (n - 1);
	b -= v; 
//	cout << a << "  " << b << endl;
	as.clear();
	dfs(a, b);
	repr(i, 0, as.size()) cout << as[i]; cout << endl;
}
bool f[81][81][3005][2];
char ptt[81][81][3005][2];
void dfss(int a, int b, int c, int d) {
	if (!a) return;
	if (ptt[a][b][c][d] == -1) return dfss(a, b, c, 0);
	int dd = b < n ? a : n - 1;
	if (b) {
		putchar('1');
		dfss(a - 1, b - 1, c - dd, d);
	} else {
		putchar('0');
		dfss(a - 1, ptt[a][b][c][d], c - dd, d);
	}
}
void sol3() {
	memset(f, 0, sizeof(f));
	memset(ptt, 0, sizeof(ptt));
	f[0][0][0][0] = 1;
	rep(i, 1, 80) {
		rep(j, 0, i) {
			rep(K, 0, k) {
				rep(l, 0, 1) {
					int dd = j < n ? i : n - 1;
					if (dd > K) continue;
					if (!j) {
						rep(J, 0, i - 1) {
							if (f[i - 1][J][K - dd][l]) {
								f[i][j][K][l] = 1;
								ptt[i][j][K][l] = J;
								break;
							}
						}
						continue;
					}
					f[i][j][K][l] = f[i - 1][j - 1][K - dd][l];
				}
				if (j >= n) {
					if (!f[i][j][K][1] && f[i][j][K][0]) {
						f[i][j][K][1] = 1;
						ptt[i][j][K][1] = -1;
					}
				}
			}
			if (f[i][j][k][1]) {
				dfss(i, j, k, 1);
				putchar(10);
				return;
			}
		}
	}
	puts("Impossible");
}
void solve(int cs) {
	cin >> n >> k >> s + 1;
	if (cs <= 3) return sol1();
	else if (cs <= 6) return sol2();
	else if (cs <= 9) return sol3();
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, t;
	rd(c), rd(t);
	while (t--) solve(c);
}

