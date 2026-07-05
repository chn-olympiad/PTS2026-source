#include <bits/stdc++.h>
#define int long long
using namespace std;

int ccc, ttt, n, m, a[1005], b[1005], v[1005], cz[1005];
bool flag;

bool check()
{
	int l = n + 1, r = 2 * n;
	for (int i = n + 1; i <= 2 * n; i++)
	{
		cz[i] = a[i - n];
	}
	for (int i = 1; i <= n - m; i++)
	{
		if (v[i] == 1)
		{
			r += 1;
			cz[r] = cz[l] ^ cz[l + 1];
			l += 2;
		}
		if (v[i] == 2)
		{
			l -= 1;
			cz[l] = cz[r] ^ cz[r - 1];
			r -= 2;
		}
	}
	for (int i = l; i <= r; i++)
	{
		if (cz[i] != b[i - l + 1])
		{
			return false;
		}
	}
	return true;
}

void dfs(int x)
{
	if (flag == 1)
	{
		return;
	}
	if (x > n - m)
	{
		flag = check();
		return;
	}
	v[x] = 1;
	dfs(x + 1);
	if (flag == 1)
	{
		return;
	}
	v[x] = 2;
	dfs(x + 1);
	return;
}

signed main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &ccc, &ttt);
	while (ttt--)
	{
		scanf("%d%d", &n, &m);
		int sum1 = 0, sum2 = 0;
		for (int i = 1; i <= n; i++)
		{
			scanf("%d", &a[i]);
			sum1 ^= a[i];
		}
		for (int i = 1; i <= m; i++)
		{
			scanf("%d", &b[i]);
			sum2 ^= b[i];
		}
		if (sum1 != sum2)
		{
			printf("No\n");
			continue;
		}
		if (n == m)
		{
			flag = 0;
			for (int i = 1; i <= n; i++)
			{
				if (a[i] != b[i])
				{
					flag = 1;
					break;
				}
			}
			if (flag == 0)
			{
				printf("Yes\n\n");
			}
			else
			{
				printf("No\n");
			}
			continue;
		}
		if (m == 1)
		{
			printf("Yes\n");
			for (int i = 1; i < n - m; i++)
			{
				printf("1 ");
			}
			printf("1\n");
			continue;
		}
		if (m == 2 && n - m >= 18)
		{
			flag = 0;
			int j1, j2, vv;
			for (int i = 1, j, sum3; i <= n; i++)
			{
				sum3 = 0;
				for (j = i; j <= n; j++)
				{
					sum3 ^= a[j];
					if (sum3 == b[1])
					{
						flag = 1;
						j1 = i, j2 = j, vv = 1;
						break;
					}
					if (sum3 == b[2])
					{
						flag = 1;
						j1 = i, j2 = j, vv = 2;
						break;
					}
				}
			}
			if (flag == 0)
			{
				printf("No\n");
			}
			else
			{
				printf("Yes\n");
				for (int i = 1; i < n - m; i++)
				{
					printf("1 ");
				}
				printf("1\n");
			}
			continue;
		}
		if (n - m >= 18)
		{
			printf("Yes\n");
			for (int i = 1; i < n - m; i++)
			{
				printf("1 ");
			}
			printf("1\n");
			continue;
		}
		flag = 0;
		dfs(1);
		if (flag == 0)
		{
			printf("No\n");
		}
		else
		{
			printf("Yes\n");
			for (int i = 1; i < n - m; i++)
			{
				printf("%d ", v[i]);
			}
			printf("%d\n", v[n - m]);
		}
	}
	return 0;
}
