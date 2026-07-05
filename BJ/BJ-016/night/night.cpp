#include <bits/stdc++.h>
using namespace std;

const int N = 255;
int tid, T, n, m, a[N], b[N];

namespace sub1{
	int q[N * 5], hd, tl;
	bool check(int num) {
		hd = n + 1, tl = n + n;
		for (int i=1; i<=n; ++i) q[n + i] = a[i];
		for (int i=0; i<n-m; ++i) {
			if ((num >> i) & 1) q[--hd] = q[tl] ^ q[tl - 1], tl -= 2;
			else q[++tl] = q[hd] ^ q[hd + 1], hd += 2;
		}
		for (int i=1; i<=m; ++i)
			if (b[i] != q[hd + i - 1]) return false;
		return true;
	}
	void solve() {
		for (int i=0; i<(1<<(n-m)); ++i) {
			if (check(i)) {
				cout << "Yes\n";
				for (int j=0; j<n-m; ++j) cout << ((i >> j) & 1) + 1 << " ";
				cout << "\n"; return;
			}
		}
		cout << "No\n";
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios :: sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> tid >> T;
	while (T--) {
		cin >> n >> m;
		for (int i=1; i<=n; ++i) cin >> a[i];
		for (int i=1; i<=m; ++i) cin >> b[i];
		if (n - m <= 16) {
			sub1 :: solve(); continue;
		}
		if (m == 1) {
			int xr = 0;
			for (int i=1; i<=n; ++i) xr ^= a[i];
			if (xr != b[1]) cout << "No\n";
			else {
				cout << "Yes\n";
				for (int i=1; i<=n-m; ++i) cout << "1 ";
				cout << "\n";
			}
			continue;
		}
	}
	return 0;
}