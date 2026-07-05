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

const int N = 1e5 + 7;

int t, n, m, flag, a[N], b[N], c[N], d[N], ans[N];

void dfs (int l, int r, int dep)
{
	if (flag)
		return ;
	if (r - l + 1 == m)
	{
		for (int i = 1; i <= m; ++ i)
			if (b[i] != c[l + i - 1])
				return ;
		flag = 1;
		l = 1, r = n;
		for (int i = 1; i < dep; ++ i)
		{
			if (d[i] == 1)
				a[r + 1] = a[l] ^ a[l + 1], ++ r, ++ l, ++ l;
			if (d[i] == 2)
				a[l - 1] = a[r] ^ a[r - 1], -- r, -- r, -- l;
		}
		for (int i = 1; i <= n - m; ++ i)
			ans[i] = d[i];
		return ;
	}
	int x = c[l], y = c[l + 1];
	c[r + 1] = x ^ y;
	d[dep] = 1;
	dfs (l + 2, r + 1, dep + 1);
	c[l] = x, c[l + 1] = y;
	
	x = c[r], y = c[r - 1];
	c[l - 1] = x ^ y;
	d[dep] = 2;
	dfs (l - 1, r - 2, dep + 1);
	c[r] = x, c[r - 1] = y;
}

signed main ()
{
	freopen ("night.in", "r", stdin);
	freopen ("night.out", "w", stdout);
	read (), t = read ();
	while (t --)
	{
		n = read (), m = read ();
		for (int i = 1; i <= n; ++ i)
			a[i] = read ();
		for (int i = 1; i <= m; ++ i)
			b[i] = read ();
		if (m == 1)
		{
			int s = 0;
			for (int i = 1; i <= n; ++ i)
				s ^= a[i];
			if (s == b[1])
			{
				cout << "Yes\n";
				for (int i = 1; i < n; ++ i)
					cout << 1 << ' '; puts ("");
			}
			else
				cout << "No\n";
		}
		else
		{
			flag = 0;
			for (int i = n + 1; i <= n + n; ++ i)
				c[i] = a[i - n];
			dfs (n + 1, n * 2, 1);
			if (flag)
			{
				cout << "Yes\n";
				for (int i = 1; i <= n - m; ++ i)
					cout << ans[i] << ' '; puts ("");
			}
			else
				cout << "No\n";
		}
	}
	return 0;
}
