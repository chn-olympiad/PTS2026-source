#include <bits/stdc++.h>
using namespace std;

const int N = 208;
char s[N], t[N];

namespace bf
{

const int M = 15;

void solve()
{
	int n, k;
	scanf("%d%d", &n, &k);
	scanf("%s", s);
	for(int len = n; len <= M; len++)
	{
		for(int x = 0; x < (1 << len); x++)
		{
			for(int i = 0; i < len; i++)
				t[i] = '0' + ((x >> i) & 1);
			t[len] = 0;
			bool flag = false;
			int cnt = 0;
			for(int l = 0; l < len; l++)
				for(int i = 0; i < n && l + i < len; i++)
				{
					if(t[l + i] < s[i])
					{
						cnt += len - l - i;
						break;
					}
					if(t[l + i] > s[i])
						break;
					if(i == n - 1)
						flag = true;
					else
						cnt++;
				}
			if(flag && cnt == k)
			{
				puts(t);
				return;
			}
		}
	}
	puts("Impossible");
}

}

namespace sqA
{

const int M = 2008;
int f[M];
vector<int> h[M];
int g[M];

int calc(int n, int m)
{
	if(m < n)
		return m * (m + 1) / 2;
	return (n - 1) * (2 * m - n + 2) / 2;
}

void solve()
{
	int n, k;
	scanf("%d%d", &n, &k);
	scanf("%s", s);
	if(n == 1)
	{
		puts("Impossible");
		return;
	}
	for(int i = 0; i <= k + 2; i++)
		h[i].clear();
	int mx = 1;
	for(; ; mx++)
	{
		g[mx] = calc(n, mx);
		if(g[mx] > k)
		{
			--mx;
			break;
		}
	}
	memset(f, 0x3f, sizeof(f));
	const int mn = calc(n, n);
	for(int i = n; i <= mx; i++)
	{
		f[g[i]] = i;
		h[g[i]].push_back(i);
	}
	for(int m = mn; m < k; m++)
		for(int j = 1; j <= mx && g[j] + m <= k; j++)
		{
			if(f[m] + j + 1 < f[m + g[j]])
			{
				f[m + g[j]] = f[m] + j + 1;
				h[m + g[j]] = h[m];
				h[m + g[j]].push_back(j);
			}
			f[m + g[j]] = min(f[m + g[j]], f[m] + j + 1);
		}
	if(f[k] < (int)1e8)
	{
		int len = (int)h[k].size();
		for(int i = 0; i < len; i++)
		{
			for(int j = 1; j <= h[k][i]; j++)
				putchar('0');
			if(i != len - 1)
				putchar('1');
		}
		puts("");
	}
	else
		puts("Impossible");
}

}

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int cid, T;
	scanf("%d%d", &cid, &T);
	while(T--)
	{
		if(cid <= 3)
			bf::solve();
		else if(cid <= 6)
			sqA::solve();
	}
	return 0;
}