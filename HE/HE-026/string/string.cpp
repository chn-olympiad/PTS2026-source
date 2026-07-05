#include <bits/stdc++.h>
#define _for(i,a,b) for (int i = a; i <= b; ++i)
#define for_(i,a,b) for (int i = a; i >= b; --i)
typedef unsigned long long ull;
typedef long double ldb;
typedef long long ll;
typedef double db;
typedef std::pair <int, int> pii;
typedef std::pair <ll, ll> pll;
const int N = 2e5 + 10, _N = 55, P = 998244353;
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
	int ID, n, K;
	std::string S, ans, F[_N * _N];
	void In () {
		n = rnt (), K = rnt ();
		std::cin >> S;
		return;
	}
	void Solve () {
		ans = "Impossible";
		if (ID <= 3) {
			_for (m, n, 15) {
				int U = (1 << m) - 1;
				_for (Q, 0, U) {
					std::string T;
					_for (i, 0, m - 1)
						T += "01"[(Q >> i) & 1];
					ll C = 0; bool flag = false;
					_for (i, 0, m - 1) {
						int j = 0;
						while (j < std::min (m - i, n) && S[j] == T[i + j])
							++j;
						if (j == n) flag = true, C += j - 1;
						else if (S[j] < T[i + j]) C += j;
						else C += m - i;
					}
					if (flag && C == K) {
						ans = T;
						return;
					}
				}
			}
		}
		else {
			if (n == 1) return;
			int W = 0; F[0] = "1";
			_for (i, 1, n * n) F[i] = "-1";
			_for (i, 1, n - 1)
				W += i, F[W] = F[W - i] + '0';
			W += n - 1;
			if (W > K) return;
			_for (i, 1, W) if (F[i] == "-1") {
				pii pos (N, -1);
				_for (j, 1, i - 1) if (pos.first > F[j].size () + F[i - j].size ())
					pos = pii (F[j].size () + F[i - j].size (), j);
				if (pos.second == -1)
					F[i] = "-1";
				else
					F[i] = F[pos.second] + F[i - pos.second];
			}
			F[0] = "";
			int T = n;
			while (W <= K) {
				if (K - W <= n * n && F[K - W] != "-1") {
					if (ans[0] == 'I' || ans.size () > S.size () + F[K - W].size ())
						ans = S + F[K - W];
				}
				W += std::min (++T, n - 1), S += '0';
			}
		}
		return;
	}
	void Out () {
		std::cout << ans << std::endl;
		return;
	}
}
int main () {
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);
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
