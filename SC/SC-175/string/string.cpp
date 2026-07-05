#include <bits/stdc++.h>
using namespace std;

const int N = 205;

int c, T, n, k, num;
bool flaga;
int s[N], t[N];

bool check(int i, int len)
{
	for (int j = 1; j <= len; j++)
	{
		int k = i + j - 1;
		if (s[j] < t[k]) return 0;
		if (s[j] > t[k]) return 1;
	}
	if (len < n) return 1;
	return 0;
}

void dfs(int u)
{
	if (flaga) return;
	if (u == num + 1)
	{
		bool flag = 0;
		for (int i = 1; i + n - 1 <= num; i++)
		{
			bool f = 1;
			for (int j = 1; j <= n; j++)
			{
				if (t[i + j - 1] != s[j])
				{
					f = 0;
					break;
				}
			}
			if (f)
			{
				flag = 1;
				break;
			}
		}
		if (!flag) return;
		int cnt = 0;
		for (int len = 1; len <= num; len++)
		{
			for (int i = 1; i + len - 1 <= num; i++)
			{
				if (check(i, len))
				{
					cnt++;
				}
			}
		}
		if (cnt == k)
		{
			flaga = 1;
			for (int i = 1; i <= num; i++)
				printf("%d", t[i]);
			printf("\n");
		}
		return;
	}
	t[u] = 0;
	dfs(u + 1);
	if (flaga) return;
	t[u] = 1;
	dfs(u + 1);
	if (flaga) return;
}

int calc(int len, int n)
{
	int res = 0;
	for (int i = 1; i < n; i++)
		if (len - i + 1 >= 0) res += (len - i + 1);
	return res;
}

void solve()
{
	scanf("%d%d", &n, &k);
	int cnt0 = 0, cnt1 = 0;
	for (int i = 1; i <= n; i++)
	{
		scanf("%1d", &s[i]);
		cnt0 += (s[i] == 0);
		cnt1 += (s[i] == 1);
	}
	if (n == 1 && cnt0 == n)
	{
		printf("Impossible\n");
		return;
	}
	if (n <= 15 && k <= 200)
	{
		for (int i = n; i <= 15; i++)
		{
			num = i;
			dfs(1);
			if (flaga) break;
		}
		if (!flaga) printf("Impossible\n");
		flaga = 0;
	}
	else if (cnt0 == n)
	{
		if (k < n * (n + 1) / 2 - 1)
		{
			printf("Impossible\n");
			return;
		}
		vector<int> ans;
		while (k > 0)
		{
			int len = 0;
			while (k >= calc(len + 1, n))
			{
				len++;
				ans.push_back(0);
			}
			k -= calc(len, n);
			len = 0;
			if (k > 0) ans.push_back(1);
		}
		k -= (n * (n + 1) / 2 - 1);
		for (int i : ans) printf("%d", i);
		printf("\n");
	}
}

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &c, &T);
	while (T--) solve();
	return 0;
}