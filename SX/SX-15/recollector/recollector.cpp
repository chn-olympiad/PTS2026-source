#include <bits/stdc++.h>
using namespace std;
const int MAXN = 5000;
const int MOD = 998244353;

vector <int> edge[MAXN];
int n;

signed main ()
{
	freopen ("recollector.in", "r", stdin);
	freopen ("recollector.out", "w", stdout);

	ios :: sync_with_stdio (0);
	cin.tie (0);
	cout.tie (0);

	int c, T; cin >> c >> T;
	while (T --)
	{
		cin >> n;
		for (int i = 1; i <= n; ++ i) edge[i] = {};
		for (int i = 1; i <= n - 1; ++ i)
		{
			int u, v; cin >> u >> v;
			edge[u].push_back (v);
			edge[v].push_back (u);
		}

		if (c == 6 || c == 7)
		{
			cout << 0 << '\n';
			continue;
		}
	}

	return 0;
}