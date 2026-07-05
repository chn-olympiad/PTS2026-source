#include <bits/stdc++.h>
using namespace std;

inline int read() {
	int res = 0;
	char ch = getchar();
	while (ch < '0' || ch > '9') ch = getchar();
	while (ch >= '0' && ch <= '9') res = (res << 3) + (res << 1) + (ch ^ 48), ch = getchar();
	return res;
}

// #define endl '\n'

const int N = 1 << 8;
int n, m, a[N], b[N];
namespace A {
	int l, r, t[N], s;
	inline void solve() {
		n = read(), m = read(), s = 0;
		for (int i = 1; i <= n; ++i) s ^= a[i] = read();
		for (int i = 1; i <= m; ++i) s ^= b[i] = read();
		if (s != 0) {
			cout << "No" << endl;
			return;
		}
		for (int i = 0; i < (1 << (n - m)); ++i) {
			l = n + 1, r = n + n;
			for (int j = 1; j <= n; ++j) t[j + n] = a[j];
			for (int j = 0; j < n - m; ++j) {
				if (!(i >> j & 1)) {
					t[++r] = t[l] ^ t[l + 1];
					l += 2;
				} else {
					t[--l] = t[r] ^ t[r - 1];
					r -= 2;
				}
			}
			bool f = true;
			for (int j = 1; j <= m; ++j)
				if (b[j] != t[l + j - 1]) {
					f = false;
					break;
				}
			if (f) {
				cout << "Yes" << endl;
				for (int j = 0; j < n - m; ++j)
					cout << 1 + (i >> j & 1) << " ";
				cout << endl;
				return;
			}
		}
		cout << "No" << endl;
	}
}
namespace B {
	int s;
	inline void solve() {
		n = read(), m = read(), s = 0;
		for (int i = 1; i <= n; ++i) s ^= a[i] = read();
		for (int i = 1; i <= m; ++i) s ^= b[i] = read();
		if (s != 0) {
			cout << "No" << endl;
			return;
		}
		cout << "Yes" << endl;
		for (int i = 1; i < n; ++i) cout << 1 << " ";
		cout << endl;
	}
}
int gl[N][N], gr[N][N];
inline bool dfsl(int l, int r) {
	if (l < 0 || r < 0) return false;
	if (~gl[l][r]) return gl[l][r];
	if (l == 0 && r == 1) return true;
	if (r >= 2 && dfsl(l + 1, r - 2)) {
		gl[l][r] = 1;
		return true;
	}
	if (l >= 2 && dfsl(l - 2, r + 1)) {
		gl[l][r] = 2;
		return true;
	}
	gl[l][r] = 0;
	return false;
}
inline void outputl(int l, int r) {
	if (l == 0 && r == 1) return;
	cout << gl[l][r] << " ";
	if (gl[l][r] == 1) outputl(l + 1, r - 2);
	else outputl(l - 2, r + 1);
}
inline bool dfsr(int l, int r) {
	if (l < 0 || r < 0) return false;
	if (~gr[l][r]) return gr[l][r];
	if (r == 0 && l == 1) return true;
	if (r >= 2 && dfsr(l + 1, r - 2)) {
		gr[l][r] = 1;
		return true;
	}
	if (l >= 2 && dfsr(l - 2, r + 1)) {
		gr[l][r] = 2;
		return true;
	}
	gr[l][r] = 0;
	return false;
}
inline void outputr(int l, int r) {
	if (r == 0 && l == 1) return;
	cout << gr[l][r] << " ";
	if (gr[l][r] == 1) outputr(l + 1, r - 2);
	else outputr(l - 2, r + 1);
}
namespace C {
	int s[N];
	inline void solve() {
		n = read(), m = read();
		for (int i = 1; i <= n; ++i) s[i] = s[i - 1] ^ (a[i] = read());
		for (int i = 1; i <= m; ++i) b[i] = read();
		if (s[n] ^ b[1] ^ b[2]) return;
		for (int l = 1; l <= n; ++l)
			for (int r = l; r <= n; ++r) {
				if (l == 1 && r == n) continue;
				int t = s[r] ^ s[l - 1], len = r - l + 1;
				// if (t == b[1]) cout << "b1 " << l << " " << r << endl;
				// if (t == b[2]) cout << "br " << l << " " << r << endl;
				if (dfsl(n - r, l - 1)) {
					if (dfsr(len, 0) && t == b[2]) {
						cout << "Yes" << endl;
						// for (int j = 0; j < n - m; ++j) cout << 1 << " ";
						outputl(n - r, l - 1), outputr(len, 0);
						cout << endl;
						return;
					}
					if (dfsl(len, 0) && t == b[1]) {
						cout << "Yes" << endl;
						// for (int j = 0; j < n - m; ++j) cout << 1 << " ";
						outputl(n - r, l - 1), outputl(len, 0);
						cout << endl;
						return;
					}
				}
				if (dfsr(n - r, l - 1)) {
					if (dfsl(0, len) && t == b[1]) {
						cout << "Yes" << endl;
						// for (int j = 0; j < n - m; ++j) cout << 1 << " ";
						outputr(n - r, l - 1), outputl(0, len);
						cout << endl;
						return;
					}
					if (dfsr(0, len) && t == b[2]) {
						cout << "Yes" << endl;
						// for (int j = 0; j < n - m; ++j) cout << 1 << " ";
						outputr(n - 2, l - 1), outputr(0, len);
						cout << endl;
						return;
					}
				}
			}
		cout << "No" << endl;
	}
}
namespace D {
	int s[N], sum;
	inline int calc(int l, int r) {
		if (l > r) return s[r] ^ s[l - 1] ^ s[n];
		else return s[r] ^ s[l - 1];
	}
	inline void solve() {
		n = read(), m = read(), sum = 0;
		for (int i = 1; i <= n; ++i) sum ^= a[i] = read();
		for (int i = 1; i <= m; ++i) sum ^= b[i] = read();
		if (n == m) {
			for (int i = 1; i <= n; ++i)
				if (a[i] != b[i]) {
					cout << "No" << endl;
					return;
				}
			cout << "Yes" << endl << endl;
			return;
		}
		if (sum) {
			cout << "No" << endl;
			return;
		}
		for (int i = 1; i <= n; ++i) s[i] = s[i - 1] ^ a[i];
		for (int i = 1; i <= n; ++i) {
			int p = 1, q = i;
			for (int j = 1; j <= m && ~q; ++j) {
				int t = q;
				while (true) {
					bool f = false;
					if (calc(q, t) == b[j]) {
						if (t < q && dfsl(n - q, t)) f = true;
						else if (t <= i && dfsl(0, t - q + 1)) f = true; 
						else if (dfsr(0, t - q + 1)) f = true;
					}
					t = t == n? 1 : t + 1;
					if (f) {
						q = t;
						break;
					}
					if (t == i) {
						q = -1;
						break;
					}
				}
			}
			if (~q) {
				cout << "Yes" << endl;
				for (int i = 0; i < n - m; ++i)
					cout << 1 << " ";
				cout << endl;
				return;
			}
		}
		reverse(a + 1, a + n + 1);
		reverse(b + 1, b + m + 1);
		for (int i = 1; i <= n; ++i) {
			int p = 1, q = i;
			for (int j = 1; j <= m && ~q; ++j) {
				int t = q;
				while (true) {
					bool f = false;
					if (calc(q, t) == b[j]) {
						if (t < q && dfsl(n - q, t)) f = true;
						else if (t <= i && dfsl(0, t - q + 1)) f = true; 
						else if (dfsr(0, t - q + 1)) f = true;
					}
					t = t == n? 1 : t + 1;
					if (f) {
						q = t;
						break;
					}
					if (t == i) {
						q = -1;
						break;
					}
				}
			}
			if (~q) {
				cout << "Yes" << endl;
				for (int i = 0; i < n - m; ++i)
					cout << 1 << " ";
				cout << endl;
				return;
			}
		}
		cout << "No" << endl;
	}
}

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	memset(gl, -1, sizeof(gl));
	memset(gr, -1, sizeof(gr));
	int c = read(), t = read();
	while (t--) {
		if (c <= 2) A :: solve();
		else if (c == 3) B :: solve();
		else if (c <= 6) C :: solve();
		else D :: solve();
	}
	return 0;
}