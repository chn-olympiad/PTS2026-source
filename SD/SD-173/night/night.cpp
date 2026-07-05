#include <iostream>
#include <cstdio>
using namespace std;
long long c, t, n, m, a[255], aa[255], head, tail, b[255], as, bs;
bool op[255], ok;
bool check()
{
	head = 101;
	tail = 100;
	for (int i = 1;i <= n;i++)
	{
		aa[++tail] = a[i];
	}
	for (int i = 1;i <= n - m;i++)
	{
		if (op[i])
		{
			aa[--head] = aa[tail - 1] ^ aa[tail];
			tail -= 2;
		}
		else
		{
			aa[++tail] = aa[head] ^ aa[head + 1];
			head += 2;
		}
	}
	for (int i = 0;i < m;i++)
	{
		if (aa[head + i] - b[1 + i])
		{
			return 0;
		}
	}
	return 1;
}
void dfs(int nowi)
{
	if (nowi == n - m + 1)
	{
		if (check())
		{
			ok = 1;
		}
		return;
	}
	op[nowi] = 0;
	dfs(nowi + 1);
	if (ok)
	{
		return;
	}
	op[nowi] = 1;
	dfs(nowi + 1);
	if (ok)
	{
		return;
	}
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	while (t--)
	{
		cin >> n >> m;
		as = bs = 0;
		for (int i = 1;i <= n;i++)
		{
			cin >> a[i];
			as ^= a[i];
		}
		for (int i = 1;i <= m;i++)
		{
			cin >> b[i];
			bs ^= b[i];
		}
		if (as - bs)
		{
			cout << "No\n";
			continue;
		}
//		if (c == 1 || c == 2)
//		{
			ok = 0;
			dfs(1);
			if (ok)
			{
				cout << "Yes\n";
				for (int i = 1;i <= n - m;i++)
				{
					cout << (int)op[i] + 1 << " ";
				}
				cout << "\n"; 
			}
			else
			{
				cout << "No\n";
			}
//		}
	}
	return 0;
}//12pts
