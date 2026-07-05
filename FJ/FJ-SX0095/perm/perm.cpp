#include "perm.h"
#include<bits/stdc++.h>
void init(int c, int t)
{
    return;
}
std::vector<int> perm(int n)
{
	std::vector<int> p;
	int vis[30010];
	memset(vis, -1, sizeof vis);
	for(int i = 0;i < n;i ++) p[i] = -1;
	p[0] = query(1, n - 1);
	p[n - 1] = query(0, n - 2);
	vis[p[0]] = 0, vis[p[n - 1]] = n - 1;
	if(vis[0] == -1)
	{
		int l = 0, r = n - 1;
		while(l < r)
		{
			int mid = (l + r) >> 1;
			if(query(l, mid) == 0) l = mid + 1;
			else r = mid;
		}
			vis[0] = l, p[l] = 0;
	}
	int l1 = vis[0] , r1 = vis[0];
	int i = 1;
	for(i = 1;i < n;i ++)
	{
		if(vis[i] != -1) continue;
		if(l1 > r1)
		{
			int t = l1;
			l1 = r1;
			r1 = t;
		}
		if(l1 <= 1 && r1 >= n - 2) break;
		if(query(l1, r1) != i)
		{
			for(int j = l1 + 1;j <= r1;j ++)
				if(vis[j] == -1) p[j] = i, vis[i] = j;
			continue;
		}
		int l = 0, r = n - 1;
		if(query(0, r1) == i)
		{
			l = r1 + 1;
			while(l < r)
			{
				int mid = (l + r) >> 1;
				if(query(0, mid) == i) l = mid + 1;
				else r = mid;
			}
		}
		else
		{
			r = l1 - 1;
			while(l < r)
			{
				int mid = (l + r + 1) >> 1;
				if(query(mid, n - 1) == i) r = mid - 1;
				else l = mid;
			}
		}
		p[l] = i, vis[i] = l;
		l1 = std::min(l, l1), r1 = std::max(r, r1);
	}
	for(int u = 0;u < n;u ++)
        if(vis[u] == -1)
        {
            i = u;
            break;
        }
	for(int j = 0;j < n;j ++)
		if(p[j] == -1)
        {
            while(vis[i] != -1) i ++;
            p[j] = i ++;
        }
    return p;
}
