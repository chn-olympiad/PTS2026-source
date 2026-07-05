#include<bits/stdc++.h>
typedef int int32;
#define int long long
using namespace std;
const int N = 250 + 5;
int c, t, n, m, a[N], b[N];
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	while (t--)
	{
		cin >> n >> m;
		for (int i = 1; i <= n; i++)
			cin >> a[i];
		for (int i = 1; i <= m; i++)
			cin >> b[i];
		if (n == m)
		{
			bool f = true;
			for (int i = 1; i <= n; i++)
				f &= a[i] == b[i];
			if (f)
				cout << "Yes\n\n";
			else
				cout << "No\n";
		}
		else
		{
			bool f = true;
			int sum = 0;
			for (int i = 1; i <= n; i++)
				sum ^= a[i];
			for (int i = 1; i <= m; i++)
				sum ^= b[i];
			if (sum)
				cout << "No\n";
			else
				cout << "No\n";
		}
	}
	return 0;
}