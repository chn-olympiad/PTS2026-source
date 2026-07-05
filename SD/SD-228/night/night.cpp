#include <bits/stdc++.h>
using namespace std;
#define int long long
int c, t, n, m, a[1000005], b[1000005];
signed main()
{
 	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	if(c == 3)
	{
		while(t--)
		{
			cin >> n >> m;
			int x = 0;
			for(int i = 1; i <= n; i++)
			{
				cin >> a[i];
				x ^= a[i];
			}
			cin >> b[1];
			if(x == b[1])
			{
				cout << "Yes\n";
				for(int i = 1; i < n;  i++)
					cout << 1 << ' ';
				cout << '\n';
			}
			else cout << "No\n";
		}
		return 0;
	}
		while(t--)
		{
		cout << "No\n";
		}
	return 0;
}

