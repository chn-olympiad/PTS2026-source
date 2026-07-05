#include <bits/stdc++.h>
#define int long long

using namespace std;

typedef long long ll;

const int N = 1005;
const int Mod = 998244353;

ll qpow(ll a, int b) {
	if (!a) return 0;
	ll res = 1;
	while (b) {
		if (b & 1) res = res * a % Mod;
		a = a * a % Mod, b >>= 1;
	}
	return res;
}

ll getinv(ll a) {
	return qpow(a, Mod - 2);
}

int a[N], b[N], c[N * 4];

void solve() {
	int n, m; cin >> n >> m;
	for (int i = 1; i <= n; i ++) cin >> a[i];
	for (int i = 1; i <= m; i ++) cin >> b[i];
	if (m == n) {
		bool f = 1;
		for (int i = 1; i <= n; i ++) {
			if (a[i] != b[i]) {
				f = 0; break;
			}
		}
		if (f) cout << "Yes\n\n";
		else cout << "No\n";
		return;
	}
	if (m == 1) {
		int x = 0;
		for (int i = 1; i <= n; i ++) x ^= a[i];
		if (x == b[1]) {
			cout << "Yes\n";
			for (int i = 1; i < n; i ++) cout << 1 << ' ';
			cout << endl;
		} else cout << "No\n";
	} else {
		for (int i = 0; i < (1 << (n - m + 1)); i ++) {
//			printf("i = %d\n", i);
			int l = n, r = n * 2 - 1;
			for (int j = l; j <= r; j ++) c[j] = a[j - l + 1];
			for (int j = 1; j <= n - m; j ++) {
				if (i & (1 << (j - 1))) {
					c[ ++ r] = c[l] ^ c[l + 1];
					l += 2;
				} else {
					c[ -- l] = c[r] ^ c[r - 1];
					r -= 2;
				}
			}
			bool f = 1;
			for (int j = l; j <= r; j ++) {
				if (c[j] != b[j - l + 1]) {
					f = 0; break;
				}
			}
			if (f) {
				cout << "Yes\n";
				for (int j = 1; j <= n - m; j ++) {
					if (i & (1 << (j - 1))) cout << 1 << ' ';
					else cout << 2 << ' ';
				}
				cout << endl;
				return;
			}
		}
		cout << "No\n";
	}
}

signed main() {
//	freopen("data.txt", "r", stdin);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
//	ios::sync_with_stdio(0);
//	cin.tie(0), cout.tie(0);
	int c, T; cin >> c >> T;
	while (T --) {
		solve();
	}
	return 0;
}

