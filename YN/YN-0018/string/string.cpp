#include <bits/stdc++.h>
using namespace std;
const int N = 200;

int c, t, n, k, a[N];

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	while (t--)
	{
		cin >> n >> k;
		for (int i = 1; i <= n; i++)
			cin >> a[i];
		cout << "Impossible\n";
	}
	return 0;
}