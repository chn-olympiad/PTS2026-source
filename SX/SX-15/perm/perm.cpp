#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int MAXN = 5e4 + 10;
const int INF = 1e9;

int C, T;
vector <int> ans;
int res[MAXN];
int vis[MAXN];
int flag[MAXN];
int mx;

void init (int c, int t)
{
	C = c, T = t;
}

vector <int> solve1 (int n)
{
	res[0] = 0;
	vis[0] = 1;
	flag[0] = 1;
	int cur = 1;
	int idx = 1;
	for (; idx <= n - 1; ++ idx)
	{
		int a = query (0, idx);
		if (a > cur)
		{
			res[idx] = cur;
			vis[idx] = 1;
			flag[cur] = 1;
			cur = a;
		}
	}
	mx = 1;
	int j = 1;
	int tj = j;
	while (j < n && tj < n)
	{
		while (!vis[j]) j ++;
		while (tj < j)
		{
			if (!vis[tj])
			{
				while (flag[mx]) mx ++;
			    res[tj] = mx;
			    flag[mx] = 1;
			}
			tj ++;
		}
		j ++;
	}

	while (tj < n)
	{
		if (!vis[tj])
		{
			while (flag[mx]) mx ++;
		    res[tj] = mx;
		    flag[mx] = 1;
		}
		tj ++;
	}

	for (int t = 0; t < n; ++ t) ans.push_back (res[t]);
	return ans;
}

vector <int> perm (int n)
{
	memset (vis, 0, sizeof vis);
	memset (flag, 0, sizeof flag);
	ans = {};
	if (C == 9 || C == 10)
	{
		return solve1 (n);
	}
	int l = 0, r = n - 1;
	int pos0 = 0;
	while (l <= r)
	{
		int mid = (l + r) >> 1;
		if (query (0, mid) > 0)
		{
			pos0 = mid;
			r = mid - 1;
		}
		else l = mid + 1;
	}
	res[pos0] = 0;
	vis[pos0] = 1;
	flag[0] = 1;

	int cur = query (0, pos0);
	int idx = pos0 + 1;
	for (; idx <= n - 1; ++ idx)
	{
		int a = query (0, idx);
		if (a > cur)
		{
			res[idx] = cur;
			vis[idx] = 1;
			flag[cur] = 1;
			cur = a;
		}
	}
	cur = query (pos0, n - 1);
	idx = pos0 - 1;
	for (; idx >= 0; -- idx)
	{
		int a = query (idx, n - 1);
		if (a > cur)
		{
			res[idx] = cur;
			vis[idx] = 1;
			flag[cur] = 1;
			cur = a;
		}
	}

	mx = 1;

	int i = pos0 - 1, j = pos0 + 1;
	int ti = i, tj = j;
	while (i >= 0 && j < n && ti >= 0 && tj < n)
	{
		while (!vis[i]) i --;
		while (!vis[j]) j ++;
		if (res[i] < res[j])
		{
			while (ti > i)
			{
				if (!vis[ti])
				{
					while (flag[mx]) mx ++;
				    res[ti] = mx;
				    flag[mx] = 1;
				}
				ti --;
			}
			i --;
		}
		else
		{
			while (tj < j)
			{
				if (!vis[tj])
				{
					while (flag[mx]) mx ++;
				    res[tj] = mx;
				    flag[mx] = 1;
				}
				tj ++;
			}
			j ++;
		}
	}

	while (ti >= 0)
	{
		if (!vis[ti])
		{
			while (flag[mx]) mx ++;
			res[ti] = mx;
			flag[mx] = 1;
		}
		ti --;
	}

	while (tj < n)
	{
		if (!vis[tj])
		{
			while (flag[mx]) mx ++;
		    res[tj] = mx;
		    flag[mx] = 1;
		}
		tj ++;
	}

	for (int t = 0; t < n; ++ t) ans.push_back (res[t]);

	return ans;
}