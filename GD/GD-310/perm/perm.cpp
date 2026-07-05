#include "perm.h"
void init(int c, int t)
{
	return;
}
int sz[30020];
void add(int i, int n, int x)
{
	for(; i <= n; i += i&-i)
		sz[i] += x;
}
int sum(int i)
{
	int sum = 0;
	for(; i > 0; i = i&(i-1))
		sum += sz[i];
	return sum;
}
std::vector<int> perm(int n)
{
	std::vector<int> pm(n);
	for(int i = 0; i < n; i++)
		pm[i] = n, sz[i+1] = 0;
	for(int i = 1; i <= n; i++)
		add(i, n, 1);
	int l = 0, r = n, mid;
	while(l < r)
	{
		mid = l+r>>1;
		if(query(l, mid) == 0)
			l  = mid+1;
		else
			r = mid;
	}
	pm[l] = 0;
	add(l+1, n, -1);
	int ll = l, rr = l;
	for(int i = 1; i < n; i++)
	{
		if(query(ll, rr) > i)
		{
			int l = ll+1, r = rr-1, ss = sum(ll+1);
			while(l < r)
			{
				mid = l+r>>1;
				if(sum(mid+1) == ss)
					l = mid+1;
				else
					r = mid;
			}
			pm[l] = i;
			add(l+1, n, -1);
			continue;
		}
		if(query(0, rr) > i)
		{
			l = 0, r = ll-1;
			while(l < r)
			{
				int mid = l+r>>1;
				if(query(mid+1, rr) > i)
					l = mid+1;
				else
					r = mid;
			}
			pm[l] = i;
			add(l+1, n, -1);
			ll = l;
			continue;
		}
		l = rr+1, r = n-1;
		while(l < r)
		{
			int mid = l+r>>1;
			if(query(ll, mid) > i)
				r = mid;
			else
				l = mid+1;
		}
		pm[l] = i;
		add(l+1, n, -1);
		rr = l;
	}
	return pm;
}
