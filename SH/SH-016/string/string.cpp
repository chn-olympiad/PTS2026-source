#include <bits/stdc++.h>
#define int long long
using namespace std;
int c, t, n, k;
int s[307], ans[307];
bool chk1(int k)
{
	for (int i = 1; i <= k - n + 1; i++)
	{
		int flg = 1;
		for (int j = 1; j <= n; j++)
			flg &= (s[j] == ans[i + j - 1]);
		if (flg)
			return 1;
	}
	return 0;
}
bool chk2(int u)
{
	int ret = 0;
	for (int i = 1; i <= u; i++)
	{
		bool flg = 0;
		for (int j = 1; j <= u - i + 1; j++)
		{
			flg |= (ans[i + j - 1] < s[j]);
			if (!flg && (ans[i + j - 1] > s[j] || j >= n))
				break;
			ret++; 
		}
	}
	return (ret == k);
}
void solve1()
{
	for (int k = n; k <= 15; k++)
	for (int i = 0; i < (1 << k); i++)
	{
		for (int j = 1; j <= k; j++)
			ans[j] = (i >> (j - 1) & 1);
		if (chk1(k) && chk2(k))
		{
			for (int j = 1; j <= k; j++)
				cout << ans[j];
			cout << "\n";
			return;
		}
	}
	puts("Impossible");
}
int dp[2][24007];
void chk(int a, int b)
{
	for (int j = 1; j <= 2000; j++)
	{
		if (j <= n)
		{
			int k = j * (j + 1) / 2;
			if (b < k)
				continue;
			if (dp[a][b] - 1 - j == dp[a][b - k])
			{
				if (a != 0 || b - k != 0)
					chk(a, b - k), cout << '1';
				for (int i = 1; i <= j; i++)
					cout << '0';
				return;
			}
		}
		else if (a != 0)
		{
			int k = j * n - n * (n - 1) / 2;
			if (b < k)
				continue;
			if (dp[a][b] - 1 - j == dp[0][b - k])
			{
				if (b - k != 0)
					chk(0, b - k), cout << '1';
				for (int i = 1; i <= j; i++)
					cout << '0';
				return;
			}
			if (dp[a][b] - 1 - j == dp[1][b - k])
			{
				chk(1, b - k), cout << '1';
				for (int i = 1; i <= j; i++)
					cout << '0';
				return;
			}
		}
	}
	cout << "Impossible";
}
void solve2()
{
	memset(dp, 0x3f, sizeof dp);
	dp[0][0] = 0; --n;
	for (int t = 0; t <= k; t++)
		for (int j = 1; j <= 2000; j++)
		{
			int x = (j <= n) ? (j * (j + 1) / 2) : (j * n - n * (n - 1) / 2);
			if (t + x > k)
				continue;
			if (j <= n)
				dp[0][t + x] = min(dp[0][t + x], dp[0][t] + 1 + j),
				dp[1][t + x] = min(dp[1][t + x], dp[1][t] + 1 + j);
			else
				dp[1][t + x] = min(dp[1][t + x], dp[0][t] + 1 + j),
				dp[1][t + x] = min(dp[1][t + x], dp[1][t] + 1 + j);
		}
	chk(1, k);
	cout << '\n';
}
signed main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%lld%lld", &c, &t);
	while (t--)
	{
		scanf("%lld%lld", &n, &k);
		for (int i = 1; i <= n; i++)
			scanf("%1lld", s + i);
		if (c <= 3)
			solve1();
		else if (c <= 6)
			solve2();
		else
			solve1();
	}
}
