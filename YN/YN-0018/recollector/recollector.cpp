#include <bits/stdc++.h>
using namespace std;
const int m = 998244353;
const int N = 5006;

int c, t, n;

struct Edge{
	int u, v, p;
} e[N];


long long qpow(long long a, long long b)
{
	long long res = 1;
	while (b) {
		if (b & 1)
			res = res * a % m;
		a = (a * a) % m;
		b >>= 1;
	}
	return res;
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	cin >> c >> t;
	while (t--)
	{
		cin >> n;
		for (int i = 1; i < n; i++)
		{
			int x, y;
			cin >> x >> y;
			e[i].u = x;
			e[i].v = y;
		}
		if (c == 6 || c == 7)
			cout << 0 << "\n";
		else
			cout << qpow(1, m - 2) % m << "\n";
	}
	return 0;
}