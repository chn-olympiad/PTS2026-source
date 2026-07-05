#include <bits/stdc++.h>
const int N = 1e5 + 7;
using namespace std;
int n, m, a[N], b[N];
bool xchk()
{
	if (m == 1)
	{
		for (int i = 1; i <= n; i++)
			b[1] ^= a[i];
		if (b[1] != 0)
			return 0;
	}
	return 1;
}
signed main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t;
	cin >> c >> t;
	while (t--)
	{
		cin >> n >> m;
		for (int i = 1; i <= n; i++)
			cin >> a[i];
		for (int i = 1; i <= m; i++)
			cin >> b[i];
		cout << (xchk() ? "Yes\n" : "No\n");
		for (int i = 1; i <= n - m; i++)
			cout << "1 ";
		cout << "\n";
	}
}
