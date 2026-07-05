//:( I defeat to finish this task.
#include <bits/stdc++.h>
using namespace std;
long long n, m, T, a[100010], b[100010], ka, kb;
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> T;
	while(T--)
	{
		cin >> n >> m;
		ka = kb = 0;
		for (long long i = 1; i <= n; i++)
			cin >> a[i], ka ^= a[i];
		for (long long i = 1; i <= m; i++)
			cin >> b[i], kb ^= b[i];
		if (ka != kb)
			cout << "No\n";
		else
		{
			cout << "Yes\n";
			for (long long i = m + 1; i <= n; i++)
				cout << "1 ";
			cout << "\n";
		}
	}
}
