#include <bits/stdc++.h>
#include "perm.h"

void init(int c, int t){
	return;
}
std::vector<int> perm(int n){
	std::vector<int> p(n);
	bool vis[30004];
	int li;
	memset(vis, 0, sizeof(vis));
	for (int i = 0; i < n; i++)
		p[i] = -1;
	int l = 1, qb = 0;
	for (int i = 1; i <= n - 1; i++)
	{
		int q = query(l, n - 1);
		if (q != qb)
		{
			vis[q] = 1;
			p[l - 1] = q;
		}
		if (q == 0)
		{
			li = l - 1;
			break;
		}
		qb = q;
		l++;
	}

	int r = n - 2;
	qb = 0;
	for (int i = 1; i <= n - 1; i++)
	{
		if (r == li - 1)
			break;
		int q = query(0, r);
		if (q == 0)
			break;
		if (q != qb)
		{
			vis[q] = 1;
			p[r + 1] = q;
		}
		qb = q;
		r--;
	}
	for (int i = 0; i < li; i++)
	{
		if (p[i] == -1)
		{
			int now = p[i - 1] + 1;
			while (vis[now])
				now++;
			p[i] = now;
			vis[now] = 1;
		}
	}
	for (int i = n - 1; i > li; i--)
	{
		if (p[i] == -1)
		{
			int now = p[i + 1] + 1;
			while (vis[now])
				now++;
			p[i] = now;
			vis[now] = 1;
		}
	}
	return p;
}