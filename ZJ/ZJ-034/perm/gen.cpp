#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector < int >;
using pii = pair < int, int >;
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define qio() cin.tie(0) -> sync_with_stdio(0)
#define L(i, l, r) for (int i = l; i <= (int)(r); i++)
#define R(i, r, l) for (int i = r; i >= (int)(l); i--)

mt19937 rnd(random_device{}());

int main() {
	int c = 0, t = 1;
	cout << c << ' ' << t << '\n';
	while (t--) {
		int n = 500; vi p(n); iota(all(p), 0); shuffle(all(p), rnd);
		int k = 200; vi lhs, rhs;
		L(i, 0, k - 1) lhs.pb(p[i]);
		L(i, k, n - 1) rhs.pb(p[i]);
		sort(all(lhs), greater < int >());
		sort(all(rhs));
		for (auto x : lhs) cout << x << ' ';
		for (auto x : rhs) cout << x << ' ';
		cout << '\n';
//		int n = 500; vi p(1, 0);
//		L(i, 1, n - 1) {
//			if (i & 1) p.pb(i);
//			else p.insert(p.begin(), i);
//		}
//		int n = 500; vi p(n); iota(all(p), 0); shuffle(all(p), rnd);
		cout << n << '\n'; for (auto x : p) cout << x << ' ';
		cout << '\n';
	}
}
