#include <bits/stdc++.h>
using namespace std;
const int maxN = 1005;
int c, t, n, m, a[maxN], b[maxN];
bool flag;
void dfs(int x)
{
	
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> c >> t;
	while (t--)
	{
		cin >> n >> m;
		for (int i = 1; i <= n; i++) { cin >> a[i]; }
		for (int i = 1; i <= m; i++) { cin >> b[i]; }
		if (m == 1)
		{
			int xor_sum = 0;
			for (int i = 1; i <= n; i++) { xor_sum ^= a[i]; }
			if (xor_sum == b[1])
			{
				cout << "Yes" << '\n';
				for (int i = 1; i <= n - m; i++) { cout << "1 " << '\n'; }
			}
			else
			{
				cout << "No" << '\n';
			}
		}
		else
		{
			flag = 0;
			dfs(1);
			cout << "No" << '\n';
		}
	}
	return 0;
}
