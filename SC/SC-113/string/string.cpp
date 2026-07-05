#include <bits/stdc++.h>
using namespace std;

const int N = 205;
int c, n, k;
char s[N];

namespace Sub1 {
	bool tag[16][1 << 15];
	void solve() {
		for (int len = 1; len <= 15; len++) {
			for (int S = 0; S < (1 << len); S++) {
				int fl = -1;
				for (int i = 0; i < min(n, len); i++) {
					if ((S >> i & 1) == (s[i + 1] - '0')) continue;
					fl = ((S >> i & 1) < (s[i + 1] - '0')); break;
				}
				if (fl != -1) tag[len][S] = fl;
				else tag[len][S] = (len < n);
			}
		}
		int staS = 0;
		for (int i = 0; i < n; i++)
			staS |= ((s[i + 1] - '0') << i);
		for (int len = n; len <= 15; len++) {
			for (int S = 0; S < (1 << len); S++) {
				int cnt = 0, fl = 0;
				for (int l = 0; l < len; l++) for (int r = l; r < len; r++) {
					int snow = ((S >> l) & ((1 << (r - l + 1)) - 1));
					fl |= (snow == staS), cnt += tag[r - l + 1][snow];
				}
				if (cnt == k && fl) {
					for (int i = 0; i < len; i++)
						putchar('0' + (S >> i & 1));
					putchar('\n');
					return ;
				}
			}
		}
		puts("Impossible");
	}
}

namespace Sub2 {
	int f[2005][2005];
	void solve() {
		f[0][0] = 0;
		for (int i = 1; i <= k; i++) f[0][i] = 1e9;
		for (int l = 1; l <= k; l++) {
			int w = (l < n) ? (l * (l + 1) / 2) : ((l - n + 1) * (n - 1) + n * (n - 1) / 2);
			for (int i = 0; i <= k; i++) f[l][i] = f[l - 1][i];
			for (int i = w; i <= k; i++) f[l][i] = min(f[l][i], f[l][i - w] + l + 1);
		}
		int ans = 1e9, pos = -1;
		for (int l = n; l <= k; l++) {
			int w = (l - n + 1) * (n - 1) + n * (n - 1) / 2;
			if (w <= k && ans > f[k][k - w] + l) {
				pos = l, ans = f[k][k - w] + l;
			}
		}
		if (ans >= 1e9) {
			puts("Impossible");
			return ;
		}
		for (int i = 1; i <= pos; i++) putchar('0');
		pos = k - ((pos - n + 1) * (n - 1) + n * (n - 1) / 2);
		for (int l = k; l >= 1; l--) {
			if (f[l][pos] == f[l - 1][pos]) continue;
			putchar('1'); for (int i = 1; i <= l; i++) putchar('0');
			pos -= ((l < n) ? (l * (l + 1) / 2) : ((l - n + 1) * (n - 1) + n * (n - 1) / 2)), l++;
		}
		putchar('\n');
		return ;
	}
}

namespace Sub3 {
	bool f[2005][2005][2][2];
	void solve() {
		for (int i = 0; i <= k; i++)
			for (int j = 0; j <= k; j++)
				for (int x = 0; x < 2; x++)
					f[i][j][x][0] = f[i][j][x][1] = 0;
		f[0][0][0][0] = 1;
		
		int pos = -1;
		for (int i = 1; i <= k; i++) {
			for (int j = 0; j <= k; j++) {
				if (j >= i) {
					for (int x = 0; x < 2; x++) {
						f[i][j][x][0] |= f[i - 1][j - i][x][0];
						f[i][j][x][0] |= f[i - 1][j - i][x][1];
					}
				}
				for (int l = 1; l <= i; l++) {
					int w = (l < n) ? (l * (l + 1) / 2 + l * (i - l)) : ((l - n + 1) * (n - 1) + n * (n - 1) / 2 + (n - 1) * (i - l));
					if (j < w) break;
					if (l < n) {
						f[i][j][0][1] |= f[i - l][j - w][0][0];
						f[i][j][1][1] |= f[i - l][j - w][1][0];
					} else {
						f[i][j][1][1] |= f[i - l][j - w][0][0];
						f[i][j][1][1] |= f[i - l][j - w][1][0];
					}
				}
			}
			if (f[i][k][1][0] || f[i][k][1][1]) {
				pos = i; break;
			}
		}
		if (pos == -1) {
			puts("Impossible");
			return ;
		}
		vector <char> ans; ans.clear();
		int j = k, x = 1, y = (f[pos][k][1][0] ? 0 : 1);
		for (int i = pos; i >= 1; ) {
//			printf("%d %d %d %d %d\n", i, j, x, y, f[i][j][x][y]);
			if (y == 0) {
				ans.push_back('0'), j -= i, i--;
				y = (f[i][j][x][0] ? 0 : 1);
			} else {
				for (int l = 1; l <= i; l++) {
					int w = (l < n) ? (l * (l + 1) / 2 + l * (i - l)) : ((l - n + 1) * (n - 1) + n * (n - 1) / 2 + (n - 1) * (i - l));
					if (j < w) break;
					if (l < n) {
						if (f[i - l][j - w][x][0]) {
							i -= l, j -= w, y = 0;
							for (int _ = 1; _ <= l; _++) ans.push_back('1');
							break;
						}
					} else if (x == 1) {
						if (f[i - l][j - w][0][0] | f[i - l][j - w][1][0]) {
							i -= l, j -= w, y = 0, x = (f[i][j][0][0] ? 0 : 1);
							for (int _ = 1; _ <= l; _++) ans.push_back('1');
							break;
						}
					}
				}
			}
		}
		reverse(ans.begin(), ans.end());
		for (auto ch : ans) putchar(ch);
		putchar('\n');
	}
}

namespace Sub4 {
	bool f[205][2005][2][2][2];
	// last = 0/1 ; reach n-p(0 is 0) ; occur s
	void solve() {
		int p = 0, pos = -1;
		while (p + 1 <= n && s[p + 1] == '0') p++;
		if (p == n) return Sub2::solve();
		memset(f, 0, sizeof f);
		f[0][0][0][0][0] = f[0][0][1][0][0] = 1;
		for (int i = 1; i <= 200; i++) {
			for (int j = 0; j <= k; j++) {
				// last = 0, now = 1
				for (int l = 1; l <= i; l++) {
					for (int z = 0; z < 2; z++)
						f[i][j][1][l >= n - p][z] |= f[i - l][j][0][0][z];
				}
				// last = 1, now = 0
				for (int lasy = 0; lasy < 2; lasy++) {
					for (int l = 1; l <= i; l++) {
						int w = l * (l + 1) / 2;
						if (l >= p) {
							w += (l - p) * (i - l);
							w += (lasy ? (n - p - 1) : (i - l));
						}
						if (j < w) break;
						f[i][j][0][0][0] |= f[i - l][j - w][1][lasy][0];
						f[i][j][0][0][1] |= f[i - l][j - w][1][lasy][1];
						if (l >= p && lasy)
							f[i][j][0][0][1] |= f[i - l][j - w][1][lasy][0];
					}
				}
			}
			if (f[i][k][0][0][1]) {
				pos = i; break;
			}
		}
		if (pos == -1) {
			puts("Impossible");
			return ;
		}
		vector <char> ans; ans.clear();
		int j = k, x = 0, y = 0, z = 1;
		for (int i = pos; i >= 1; ) {
			if (x == 1) {
				for (int l = 1; l <= i; l++) {
					if ((l >= n - p) == y && f[i - l][j][0][0][z]) {
						for (int _ = 1; _ <= l; _++) ans.push_back('1');
						i -= l, x = y = 0; break;
					}
				}
			} else {
				bool ok = 0;
				for (int lasy = 0; lasy < 2 && !ok; lasy++) {
					for (int l = 1; l <= i; l++) {
						int w = l * (l + 1) / 2;
						if (l >= p) {
							w += (l - p) * (i - l);
							w += (lasy ? (n - p - 1) : (i - l));
						}
						if (j < w) break;
						
						if (f[i - l][j - w][1][lasy][z]) {
							for (int _ = 1; _ <= l; _++) ans.push_back('0');
							i -= l, j -= w, x = 1, y = lasy; ok = 1; break;
						}
						if (z == 1) {
							if (l >= p && lasy && f[i - l][j - w][1][lasy][0]) {
								for (int _ = 1; _ <= l; _++) ans.push_back('0');
								i -= l, j -= w, x = 1, y = lasy, z = 0; ok = 1; break;
							}
						}
					}
				}
			}
		}
		
		reverse(ans.begin(), ans.end());
		for (auto ch : ans) putchar(ch);
		putchar('\n');
	}
}

void solve() {
	scanf("%d%d%s", &n, &k, s + 1);
	if (c <= 3) return Sub1::solve();
	if (c <= 6) return Sub2::solve();
	if (c <= 9) return Sub3::solve();
	if (c <= 12) return Sub4::solve();
	puts("Impossible");
}

signed main() {
//	freopen("string4.in", "r", stdin);
//	freopen("myB.txt", "w", stdout);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int T; scanf("%d%d", &c, &T);
	while (T--) solve();
	return 0;
}