#include <bits/stdc++.h>
#define N 1010
using namespace std;
typedef long long ll;
ll n, m, a[N], b[N], c[N];
void solve1() {
	ll now = 0;
	for (int i = 1; i <= n; ++i) now ^= a[i];
	if (now == b[1]) {
		cout << "Yes\n";
		for (int i = 1; i <= n - m; ++i)
			cout << "1 ";
		cout << "\n";
	}
	else cout << "No\n";
}
void solveBF() {
	ll p = n - m;
	ll nPtn = (1 << p);
	bool ok = false;
	for (int i = 1; i <= n; ++i) c[i] = a[i];
	for (int i = 0; i < nPtn; ++i) {
		ll R = n;
		for (int i = p - 1; i >= 0; --i) {
			if (!(p >> i) & 1) {
				ll tmp = c[1] ^ c[2];
				for (int i = 3; i <= R; ++i)
					c[i - 2] = c[i];
				c[R - 1] = tmp; --R;
			} else {
				ll tmp = c[R - 1] ^ c[R];
				for (int i = R - 2; i >= 1; --i)
					c[i + 1] = c[i];
				c[1] = tmp; --R;
			}
		}
		ok = true;
		for (int i = 1; i <= m; ++i)
			ok &= (c[i] == b[i]);
		if (ok) {
			cout << "Yes\n";
			for (int i = p - 1; i >= 0; --i)
				cout << ((p >> i) & 1) + 1;
			cout << "\n";
			break;
		}
	}
	if (!ok) cout << "No\n";
}
int main() {
	freopen ("night.in", "r", stdin);
	freopen ("night.out", "w", stdout);
	ll _; cin >> _ >> _;
	while (_--) {
		cin >> n >> m;
		for (int i = 1; i <= n; ++i) cin >> a[i];
		for (int i = 1; i <= m; ++i) cin >> b[i];
		if (m == 1) solve1();
		else if (n <= 16) solveBF();
	}
	return 0;
}
