#include <iostream>
using namespace std;

constexpr int MAXN = 255, MAXM = 255;
int n, m, a[MAXN], b[MAXM];

int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	
	int C, T; cin >> C >> T;
	while (T--)
	{
		cin >> n >> m;
		int axor = 0, bxor = 0;
		for (int i = 1; i <= n; i++)
		{
			cin >> a[i];
			axor ^= a[i];
		}
		for (int i = 1; i <= m; i++)
		{
			cin >> b[i];
			bxor ^= b[i];
		}
		if (axor == bxor)
		{
			cout << "Yes" << '\n';
			for (int i = 1; i <= n - m; i++)
				cout << 1 << ' ';
			cout << '\n';
		}
		else cout << "No" << '\n';
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/