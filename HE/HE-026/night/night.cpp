#include <bits/stdc++.h>
#define _for(i,a,b) for (int i = a; i <= b; ++i)
#define for_(i,a,b) for (int i = a; i >= b; --i)
typedef unsigned long long ull;
typedef long double ldb;
typedef long long ll;
typedef double db;
typedef std::pair <int, int> pii;
typedef std::pair <ll, ll> pll;
const int N = 260, P = 998244353;
const ll inf = 1ll << 60;
namespace IO {
	int rnt () {
		int x = 0, w = 1; char c = getchar ();
		while (!isdigit (c)) { if (c == '-') w = -1; c = getchar (); }
		while (isdigit (c)) x = x * 10 + (c - '0'), c = getchar ();
		return x * w;
	}
}
namespace SOLVE {
	using namespace IO;
	int ID, n, m, a[N], b[N];
	int c[N], ans[N]; bool flag;
	void In () {
		n = rnt (), m = rnt ();
		_for (i, 1, n) a[i] = rnt ();
		_for (i, 1, m) b[i] = rnt ();
		return;
	}
	void Solve () {
		flag = false;
		if (m == 1) {
			ll w = 0;
			_for (i, 1, n)
				w ^= a[i];
			if (w != b[1])
				return;
			flag = true;
			_for (i, 1, n - m)
				ans[i] = 1;
			return;
		}
		int U = (1 << (n - m)) - 1;
		_for (S, 0, U) {
			int L = n + 1, R = n * 2;
			_for (i, L, R) c[i] = a[i - n];
			_for (i, 1, n - m) {
				ans[i] = 1 + ((S >> (i - 1)) & 1);
				if (ans[i] == 1)
					c[++R] = (c[L] ^ c[L + 1]), L += 2;
				else
					c[--L] = (c[R] ^ c[R - 1]), R -= 2;
			}
			bool f = true;
			_for (i, 1, m)
				f &= (b[i] == c[L++]);
			if (f) {
				flag = true;
				break;
			}
		}
		return;
	}
	void Out () {
		if (flag) {
			puts ("Yes");
			_for (i, 1, n - m)
				printf ("%d ", ans[i]);
			puts ("");
		}
		else
			puts ("No");
		return;
	}
}
int main () {
	freopen ("night.in", "r", stdin);
	freopen ("night.out", "w", stdout);
	SOLVE::ID = IO::rnt ();
	int T = IO::rnt ();
	while (T--) {
		SOLVE::In ();
		SOLVE::Solve ();
		SOLVE::Out ();
	}
	return 0;
} /*

*/