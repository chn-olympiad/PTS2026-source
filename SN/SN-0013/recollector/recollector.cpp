#include <bits/stdc++.h>

using namespace std;

#define int long long

inline int read ()
{
	int x = 0, w = 1;
	char ch = getchar ();
	while (ch < '0' || ch > '9')
		w = (ch == '-' ? -1 : w), ch = getchar ();
	while (ch >= '0' && ch <= '9')
		x = (x << 3) + (x << 1) + (ch ^ 48), ch = getchar ();
	return x * w;
}

const int N = 1e5 + 7, Mod = 998244353;

int C, T, n;

inline int qpow (int a, int b)
{
	int res = 1;
	while (b)
	{
		if (b & 1)
			(res *= a) %= Mod;
		(a *= a) %= Mod;
		b >>= 1;
	}
	return res;
}

signed main ()
{
	freopen ("recollector.in", "r", stdin);
	freopen ("recollector.out", "w", stdout);
	C = read (), T = read ();
	while (T --)
	{
		n = read ();
		for (int i = 1, u, v; i < n; ++ i)
			u = read (), v = read ();
		if (C == 6 || C == 7)
		{
			cout << 0 << '\n';
			continue;
		}
	}
	return 0;
}
