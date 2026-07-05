#include <bits/stdc++.h>
using namespace std;

int ccc, ttt, n, k, cnt, s[100005], v[200005];
bool flag;

bool check()
{
	bool f1 = 0, f3, f4;
	int sum = 0;
	for (int i = 1, j; i <= cnt - n + 1; i++)
	{
		f3 = 1;
		for (j = i; j <= i + n - 1; j++)
		{
			if (s[j - i + 1] != v[j])
			{
				f3 = 0;
				break;
			}
		}
		if (f3 == 1)
		{
			f1 = 1;
			break;
		}
	}
	if (f1 == 0)
	{
		return false;
	}
	for (int ji = 1, i, j; ji <= cnt; ji++)
	{
		for (i = 1; i <= cnt - ji + 1; i++)
		{
			f3 = 0, f4 = 1;
			for (j = i; j <= i + ji - 1; j++)
			{
				if (s[j - i + 1] != v[j])
				{
					f4 = 0;
				}
				if (s[j - i + 1] > v[j])
				{
					f3 = 1;
					break;
				}
			}
			if (f3 == 1)
			{
				sum++;
			}
			if (f4 == 1 && n > ji)
			{
				sum++;
			}
		}
	}
	if (sum != k)
	{
		return false;
	}
	return true;
}

void dfs(int x)
{
	if (flag == 1)
	{
		return;
	}
	if (x > cnt)
	{
		if (check())
		{
			flag = 1;
		}
		return;
	}
	v[x] = 0;
	dfs(x + 1);
	if (flag == 1)
	{
		return;
	}
	v[x] = 1;
	dfs(x + 1);
}

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &ccc, &ttt);
	while (ttt--)
	{
		scanf("%d%d", &n, &k);
		for (int i = 1; i <= n; i++)
		{
			scanf("%1d", &s[i]);
		}
		if (ccc >= 4 && ccc <= 6)
		{
			if (k < (n - 1) * (n + 2) / 2 || n == 1)
			{
				printf("Impossible\n");
				continue;
			}
			int kl = (n - 1) * (n + 2) / 2;
			int xl = (k - kl) / (n - 1);
			for (int i = 1; i <= n; i++)
			{
				printf("0");
			}
			int sl = 0, ans = 1e9, ii = 0;
			for (int i = 0, ss, ss2, sum; i <= xl; i++)
			{
				ss = ss2 = k - kl - (n - 1) * i, sum = 0;
				for (int j = min(ss, n - 2); j >= 1; j--)
				{
					sum += (1 + j) * (ss / ((j + 1) * j / 2));
					ss %= (j + 1) * j / 2;
				}
				if (sum < ans)
				{
					ans = sum;
					sl = ss2;
					ii = i;
				}
			}
			for (int i = 1; i <= ii; i++)
			{
				printf("0");
			}
			for (int i = sl; i >= 1; i--)
			{
				if (i * (i + 1) / 2 <= sl)
				{
					for (int k = 1; k <= sl / (i * (i + 1) / 2); k++)
					{
						printf("1");
						for (int j = 1; j <= i; j++)
						{
							printf("0");
						}
					}
					sl %= i * (i + 1) / 2;
				}
			}
			if (sl == 1)
			{
				printf("10");
			}
			printf("\n");
			continue;
		}
		flag = 0;
		for (cnt = n; cnt <= 15; cnt++)
		{
			dfs(1);
			if (flag == 1)
			{
				break;
			}
		}
		if (flag == 0)
		{
			printf("Impossible\n");
			continue;
		}
		else
		{
			for (int i = 1; i <= cnt; i++)
			{
				printf("%d", v[i]);
			}
			printf("\n");
		}
	}
	return 0;
}
