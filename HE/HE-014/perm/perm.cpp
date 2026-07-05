#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int C;
void init(int c, int t)
{
	C = c;
}
vector<int> perm(int n)
{
	vector<int> ans(n);
	int q[11][11];
	bool vis[10];
	memset(q, 0, sizeof q);
	for (int i = 0; i < n; i++)
		for (int j = i; j < n; j++)
			q[i][j] = query(i, j);
	iota(ans.begin(), ans.end(), 0);
	do
	{
		bool flag = true;
		for (int i = 0; i < n; i++)
		{
			memset(vis, false, sizeof vis);
			for (int j = i; j < n; j++)
			{
				vis[ans[j]] = true;
				int mex;
				for (mex = 0; mex < n; mex++)
					if (!vis[mex]) break;
				if (mex != q[i][j])
				{
					flag = false;
					break;
				}
			}
			if (!flag) break;
		}
		if (flag) break;
	}
	while (next_permutation(ans.begin(), ans.end()));
	return ans;
	/*queue<int> q1, q2;
	int pos;
	for (int i = 0; i < n; i++)
		if (query(i, i)) pos = i;
	int x = 1, last = pos;
	for (int i = pos + 1, x = 1, last = pos; i < n; i++)
	{
		int y = query(pos, i);
		if (y != x)
		{
			// (x + 1) ~ (y - 1) in [last + 1, i] and ans[i] = x + 1
			ans[i] = x + 1;
			int j, k;
			for (j = last + 1, k = x + 2; j < i && k < y; j++, k++)
				ans[j] = k;
			while (j < i)
				q1.push(j++);
			while (k < y)
			{
				ans[q1.front()] = k++;
				q1.pop();
			}
			x = y;
			last = i;
		}
	}
	if (x != 1)
	{
		int i;
		for (i = x + 1; !q.empty(); i++)
		{
			ans[q.front()] = i;
			q.pop();
		}
		if (pos) ans[pos - 1] = x;
		for (int j = pos - 2; ~j; j--, i++)
			ans[j] = i;
		return ans;
	}
	x = 1, last = pos;
	for (int i = pos - 1; ~i; i--)
	{
		int y = query(i, pos);
		if (y != x)
		{
			// (x + 1) ~ (y - 1) in [i, last - 1] and ans[i] = x + 1
			ans[i] = x + 1;
			int j, k;
			for (j = last - 1, k = x + 1; j > i && k < y; j--, k++)
				ans[j] = k;
			while (j > i)
				q2.push(j--);
			while (k < y)
			{
				ans[q2.front()] = k++;
				q2.pop();
			}
			x = y;
			last = i;
		}
	}
	int i;
	for (i = x + 1; !q.empty(); i++)
	{
		ans[q.front()] = i;
		q.pop();
	}
	if (pos != n - 1) ans[pos + 1] = x;
	for (int j = pos + 2; j < n; j++, i++)
		ans[j] = i;*/
}
