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

signed main ()
{
	freopen ("industry.in", "r", stdin);
	freopen ("industry.out", "w", stdout);
	puts ("AFO");
	return 0;
}
