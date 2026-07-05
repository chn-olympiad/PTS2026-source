#include "starmap.h"
#include <algorithm>
#include <vector>
using namespace std;
int g[505][505], ans;
bool op[256], ansop[256];
void init(int c, int t){}
void dfs(int nowi, int n, int k)
{
	if (nowi == (1 << n))
	{
		int nans = 0;
		for (int i = 1;i < n;i++)
		{
			for (int j = i + 1;j <= n;j++)
			{
				nans += g[i][j];
			}
		}
		if (nans > ans)
		{
			ans = nans;
			for (int i = 1;i < 1 << n;i++)
			{
				ansop[i] = op[i];
			}
		}
		return;
	}
	if (__builtin_popcount(nowi) == k)
	{
		op[nowi] = 1;
		for (int i = 1;i < n;i++)
		{
			if ((nowi >> (i - 1)) & 1)
			{
				for (int j = i + 1;j <= n;j++)
				{
					if ((nowi >> (j - 1)) & 1)
					{
						g[i][j] ^= 1;
					}
				}
			}
		}
		dfs(nowi + 1, n, k);
		op[nowi] = 0;
		for (int i = 1;i < n;i++)
		{
			if ((nowi >> (i - 1)) & 1)
			{
				for (int j = i + 1;j <= n;j++)
				{
					if ((nowi >> (j - 1)) & 1)
					{
						g[i][j] ^= 1;
					}
				}
			}
		}
	}
	dfs(nowi + 1, n, k);
}
void starmap(int n, int m, int k, int p, vector <int> u, vector <int> v)
{
	for (int i = 0;i < (int)u.size();i++)
	{
		g[u[i]][v[i]] = 1;
	}
	if (n <= 8)
	{
		dfs(1, n, k);
		report(ans);
		for (int i = 1;i < 1 << n;i++)
		{
			if (ansop[i])
			{
				vector <int> ops;
				for (int j = 1;j <= n;j++)
				{
					if ((i >> (j - 1)) & 1)
					{
						ops.emplace_back(j);
					}
				}
				invert(ops);
			}
		}
	}
	if (k == 3)
	{
		
	}
}
