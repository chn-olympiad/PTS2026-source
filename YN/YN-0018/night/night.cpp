#include <bits/stdc++.h>
using namespace std;
const int M = 255;

int c, t, n, m, a[M], b[M], s[M];

int main()
{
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
		for (int i = 1; i <= n; i++)
			s[i] = a[i] ^ s[i - 1];
		if (c == 3)
		{
			if (s[n] == b[1])
			{
				cout << "Yes" << "\n";
				for (int i = 1; i < n; i++)
					cout << 1 << " ";
			}
			else
				cout << "No";
			cout << "\n";
		}
		else if (c == 4 || c == 5)
		{
			bool flag = 0;
			for (int j = 1; j <= n; j++)
			{
				if (s[j] == b[1] && s[n] ^ s[j] == b[2])
				{
					int x = j, y = n - j;
					if (x % 3 == 0 || y % 3 == 0)
						continue;
					if (x % 3 == 1 && y % 3 == 1)
					{
						cout << "Yes\n";
						flag = 1;
						for (int l = 1; l <= x / 3; l++)
							cout << "1 1 2 ";
						for (int l = 1; l <= y / 3; l++)
							cout << "2 2 1 ";
						break;
					}
					if (x % 3 == 2 && y % 3 == 2)
					{
						cout << "Yes\n";
						flag = 1;
						cout << "1 ";
						for (int l = 1; l <= x / 3; l++)
							cout << "1 2 1 ";
						cout << "2 ";
						for (int l = 1; l <= y / 3; l++)
							cout << "2 1 2 ";
						break;
					}
				}
				if (s[j] == b[2] && s[n] ^ s[j] == b[1])
				{
					int x = j, y = n - j;
					if (x % 3 == 0 || y % 3 == 0)
						continue;
					if (x % 3 == 1 && y % 3 == 2)
					{
						cout << "Yes\n";
						flag = 1;
						for (int l = 1; l <= x / 3; l++)
							cout << "1 1 2 ";
						cout << "2 ";
						for (int l = 1; l <= y / 3; l++)
							cout << "2 1 2 ";
						break;
					}
					if (x % 3 == 2 && y % 3 == 1)
					{
						cout << "Yes\n";
						flag = 1;
						for (int l = 1; l <= y / 3; l++)
							cout << "2 2 1 ";
						cout << "1 ";
						for (int l = 1; l <= x / 3; l++)
							cout << "1 2 1 ";
						break;
					}
				}
			}
			if (!flag)
				cout << "No";
			cout << "\n";
		}
		else if (m == 1)
		{
			if (s[n] == b[1])
			{
				cout << "Yes" << "\n";
				for (int i = 1; i < n; i++)
					cout << 1 << " ";
			}
			else
				cout << "No";
			cout << "\n";
		}
		else if (m == 2)
		{
			bool flag = 0;
			for (int j = 1; j <= n; j++)
			{
				if (s[j] == b[1] && s[n] ^ s[j] == b[2])
				{
					int x = j, y = n - j;
					if (x % 3 == 0 || y % 3 == 0)
						continue;
					if (x % 3 == 1 && y % 3 == 1)
					{
						cout << "Yes\n";
						flag = 1;
						for (int l = 1; l <= x / 3; l++)
							cout << "1 1 2 ";
						for (int l = 1; l <= y / 3; l++)
							cout << "2 2 1 ";
						break;
					}
					if (x % 3 == 2 && y % 3 == 2)
					{
						cout << "Yes\n";
						flag = 1;
						cout << "1 ";
						for (int l = 1; l <= x / 3; l++)
							cout << "1 2 1 ";
						cout << "2 ";
						for (int l = 1; l <= y / 3; l++)
							cout << "2 1 2 ";
						break;
					}
				}
				if (s[j] == b[2] && s[n] ^ s[j] == b[1])
				{
					int x = j, y = n - j;
					if (x % 3 == 0 || y % 3 == 0)
						continue;
					if (x % 3 == 1 && y % 3 == 2)
					{
						cout << "Yes\n";
						flag = 1;
						for (int l = 1; l <= x / 3; l++)
							cout << "1 1 2 ";
						cout << "2 ";
						for (int l = 1; l <= y / 3; l++)
							cout << "2 1 2 ";
						break;
					}
					if (x % 3 == 2 && y % 3 == 1)
					{
						cout << "Yes\n";
						flag = 1;
						for (int l = 1; l <= y / 3; l++)
							cout << "2 2 1 ";
						cout << "1 ";
						for (int l = 1; l <= x / 3; l++)
							cout << "1 2 1 ";
						break;
					}
				}
			}
			if (!flag)
				cout << "No";
			cout << "\n";
		}
	}
	return 0;
}