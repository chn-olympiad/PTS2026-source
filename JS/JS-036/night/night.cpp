// i love ccf
// luogu uid: 995283
// (40+?)+30+12 = (82,142) -> gunmu

#include<bits/stdc++.h>

using namespace std;

int a[255], b[255];
int q[114];

signed main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t;
	cin >> c >> t;
	while (t--) {
		int n, m;
		cin >> n >> m;
		int xr = 0;
		for (int i = 1; i <= n; i++) cin >> a[i], xr ^= a[i];
		for (int i = 1; i <= m; i++) cin >> b[i], xr ^= b[i];
		if (xr) cout << "No" << endl;
		else if (n - m > 16) {
			cout << "Yes" << endl;
			for (int i = 0; i < n - m; i++) cout << 1 << ' ';
			cout << endl;
		} else {
			int l = n - m, ans = -1;
			for (int i = 0; i < (1 << l); i++) {
				int ql = 16, qr = n + 15;
				for (int i = 1; i <= n; i++) q[i + 15] = a[i];
				for (int j = 0; j < l; j++)
					if ((i >> j) & 1) {
						q[--ql] = q[qr] ^ q[qr - 1];
						qr -= 2;
					} else {
						q[++qr] = q[ql] ^ q[ql + 1];
						ql += 2;
					}
				bool ok = true;
				for (int j = 1; j <= m; j++) ok &= (q[j + ql - 1] == b[j]);
				if (ok) {
					ans = i;
					break;
				}
			}
			if (~ans) {
				cout << "Yes" << endl;
				for (int i = 0; i < l; i++) cout << ((ans >> i) & 1) + 1 << ' ';
				cout << endl;
			} else cout << "No" << endl;
		}
	}
	return 0;
}

/*
melborp namselas gnillevart is dusty
🍬🐉🐷💕🌉
*/