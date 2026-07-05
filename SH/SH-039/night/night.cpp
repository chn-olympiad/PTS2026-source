#include <bits/stdc++.h>
#define int long long
#define For(i, a, b) for (int i = (a); i <= (b); i ++)
#define foR(i, a, b) for (int i = (a); i >= (b); i --)
using namespace std;
int cc, t;
int n, m;
vector <int> c;
int a[251], b[251];
bool ff;
void dfs (deque <int> v, deque <int> v1) {
	if (ff) return;
	if (c.size () == v.size () ) {
		For (i, 0, (int) c.size () - 1) {
			if (c[i] == v[i]) {
				if (i == (int) c.size () - 1) {
					cout << "Yes" << '\n';
					for (int i : v1) cout << i << ' ';
					cout << '\n';
					ff = 1;
				}
			} else break;
		}
		return;
	}
	deque <int> aa, bb;
	for (int i : v) aa.push_back (i);
	for (int i : v1) bb.push_back (i);
	int vvv = aa[0] ^ aa[1];
	aa.pop_front ();
	aa.pop_front ();
	aa.push_back (vvv);
	bb.push_back (1);
	dfs (aa, bb);
	aa.clear ();
	bb.clear ();
	for (int i : v) aa.push_back (i);
	for (int i : v1) bb.push_back (i);
	vvv = aa[aa.size () - 1] ^ aa[aa.size () - 2];
	aa.push_front (vvv);
	aa.pop_back ();
	aa.pop_back ();
	bb.push_back (2);
	dfs (aa, bb);
}
signed main () {
	freopen ("night.in", "r", stdin);
	freopen ("night.out", "w", stdout);
	cin >> cc >> t;
	while (t --) {
		cin >> n >> m;
		For (i, 1, n) cin >> a[i];
		For (i, 1, m) cin >> b[i];
		if (cc >= 1 && cc <= 2) {
			c.clear ();
			ff = 0;
			For (i, 1, m) c.push_back (b[i]);
			deque <int> aa, bb;
			For (i, 1, n) aa.push_back (a[i]);
			dfs (aa, bb);
			if (!ff) cout << "No" << '\n';
		} else if (cc == 3) {
			int aa = 0;
			For (i, 1, n) {
				aa ^= a[i];
			}
			if (aa == b[1]) {
				cout << "Yes" << '\n';
				For (i, 1, n - 1) cout << 1 << ' ';
			} else {
				cout << "No" << '\n';
			}
		} else if (cc == 4) {
			int aa = 0;
			For (i, 1, n) aa ^= a[i];
			For (i, 1, n) {
				if ()
			}
		}
	}
	return 0;
}
