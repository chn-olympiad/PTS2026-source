#include <bits/stdc++.h>
#define ll long long
#define mid ((l + r) >> 1)
#define lowbit(x) (x & -x)

using namespace std;

constexpr int N = 1e5 + 5;

int C, T, n, m;
int a[N], b[N];

struct Sub1 {
	int c[N];
	
	void solve() {
		for (int s = 0; s < (1 << (n - m)); ++s) {
			int l = n + 1, r = 2 * n;
			for (int i = n + 1; i <= 2 * n; ++i) {
				c[i] = a[i - n];
			}
			for (int i = 0; i < n - m; ++i) {
				if ((s >> i) & 1) {
					c[r + 1] = c[l] ^ c[l + 1];
					l += 2;
					++r;
				} else {
					c[l - 1] = c[r] ^ c[r - 1];
					r -= 2;
					--l;
				}
			}
			bool flag = true;
			for (int i = 1; i <= m; ++i) {
				flag &= (b[i] == c[l + i - 1]);
			}
			if (flag) {
				cout << "Yes\n";
				for (int i = 0; i < n - m; ++i) {
					cout << (((s >> i) & 1) ? 1 : 2) << " \n"[i == n - m - 1];
				}
				return;
			}
		}
		cout << "No\n";
	}
} S1;

void Solve() {
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	for (int i = 1; i <= m; ++i) cin >> b[i];
	
	if (n == m) {
		bool flag = true;
		for (int i = 1; i <= n; ++i) {
			flag &= (a[i] == b[i]);
		}
		cout << (flag ? "Yes\n" : "No") << '\n';
	} else if (n <= 16 && m <= 16) {
		S1.solve();
	} else if (m == 1) {
		int w = 0;
		for (int i = 1; i <= n; ++i) {
			w ^= a[i];
		}
		if (w == b[1]) {
			cout << "Yes\n";
			for (int i = 1; i < n; ++i) {
				cout << 1 << " \n"[i == n - 1];
			}
		} else {
			cout << "No\n";
		}
	} else if (m == 2) {
		
	}
}

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);

	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	cin >> C >> T;
	while (T--) {
		Solve();
	}

	return 0;
}
