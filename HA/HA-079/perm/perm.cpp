#include "perm.h"
int cx,tx,s[30005],f[30005],tail,res;
void init(int c, int t) {
	cx = c;
	tx = t;
    return;
}
int find(int bj)
{
	int l = 0, r = bj, pos = bj;
	while (l <= r)
	{
		int mid = (l+r)>>1;
		f[mid] = query(0,mid);
		if (f[mid] > 0)
		{
			pos = mid;
			r = mid - 1;
		}
		else l = mid + 1;
	}
	return pos;
}
std::vector<int> perm(int n) 
{
	std::vector<int> p;
	int pl = 0, pr = 0;
	p.resize(n);
	tail = 0;
	res = 1;
	if (cx == 9 || cx == 10)
	{
		pl = pr = 0;
		p[pl] = 0;
		for (int i=1;i<n;i++)
		{
			if (res > i)
			{
				p[s[tail--]] = i;
				continue;
			}
			for (int j=pr+1;j<n;j++)
			{
				res = query(pl,j);
				if (res > i)
				{
					pr = j;
					p[pr] = i;
					break;
				}
				else s[++tail] = j;
			}
		}
		return p;
	}
	if (cx == 11 || cx == 12)
	{
		res = 0;
		for (int i=0;i<n;i++) f[i] = query(0,i);
		for (int i=0;i<n;i++)
		{
			if (f[i] > 0)
			{
				pl = pr = i;
				p[pl] = 0;
				break;
			}
		}
		while (pr < n)
		{
			while (res+1 < f[pr]) p[--pl] = ++res;
			p[++pr] = ++res;
		}
		return p;
	}
	for (int i=0;i<n;i++) f[i] = -1;
	pl = pr = find(n-1);
	p[pl] = 0;
	for (int i=1;i<n;i++)
	{
		if (res > i)
		{
			p[s[tail--]] = i;
			continue;
		}
		if (f[pr] == -1) f[pr] = query(0,pr);
		if (f[pr] > i)
		{
			for (int j=pl-1;j>=0;j--)
			{
				res = query(j,pr);
				if (res > i)
				{
					pl = j;
					p[pl] = i;
					break;
				}
				else s[++tail] = j;
			}
		}
		else
		{
			for (int j=pr+1;j<n;j++)
			{
				res = query(pl,j);
				if (res > i)
				{
					pr = j;
					p[pr] = i;
					break;
				}
				else s[++tail] = j;
			}
		}
	}
    return p;
}
