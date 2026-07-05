#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

constexpr int N = 3e4 + 5;

array<int, N> val, vis;
int zpos, anov, n;

void init(int c, int t)
{
	
}

inline int query_mex(int l, int r)
{
	if (l == zpos && r == zpos) return 1;
	if (l == 0 && r == n - 1) return n;
	if (r > zpos) return min(val[l], val[r]);
	return min(anov, val[l]);
}

vector<int> perm(int n)
{
	::n = n;
	for (int i = 0; i < n; i++) vis[i] = 0;
	vector<int> ans(n, -1);
	zpos = -1;
	val[0] = n;
	for (int i = 1; i < n; i++)
	{
		int x = query(i, n - 1);
		if (x == 0)
		{
			zpos = i - 1;
			break;
		}
		else
		{
			val[i] = x;
		}
	}
	if (zpos == -1)
	{
		zpos = n - 1;
	}
	ans[zpos] = 0;
	anov = query(0, zpos);
	for (int i = zpos + 1; i < n; i++)
	{
		if (i == n - 1) val[i] = n;
		else val[i] = query(0, i);
	}
	int l = zpos, r = zpos;
	vector<int> epos;
	while (l != 0 || r != n - 1)
	{
		if (query_mex(l, r) != query_mex(l, n - 1))
		{
			int rval = query_mex(l, r);
			while (true)
			{
				r++;
				if (query_mex(l, r) == rval)
				{
					epos.emplace_back(r);
				}
				else
				{
					ans[r] = rval;
					int ns = query_mex(l, r);
					for (int i = rval + 1; i < ns; i++)
					{
						ans[epos.back()] = i;
						epos.pop_back();
					}
					break;
				}
			}
		}
		else
		{
			int rval = query_mex(l, r);
			while (true)
			{
				l--;
				if (query_mex(l, r) == rval)
				{
					epos.emplace_back(l);
				}
				else
				{
					ans[l] = rval;
					int ns = query_mex(l, r);
					for (int i = rval + 1; i < ns; i++)
					{
						ans[epos.back()] = i;
						epos.pop_back();
					}
					break;
				}
			}
		}
	}
	for (int i = 0; i < n; i++) if (~ans[i]) vis[ans[i]] = 1;
	int x = 0;
	for (int i = 0; i < n; i++)
	{
		if (~ans[i]) continue;
		while (vis[x]) x++;
		ans[i] = x, vis[x] = 1;
	}
	return ans;
}
