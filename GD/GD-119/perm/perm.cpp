#include<bits/stdc++.h>
#include "perm.h"
#define vc vector
#define psbk push_back
#define all(v) v.begin(), v.end()
#define fst first
#define scd second
using namespace std;
typedef pair<int, int> pii;
int testid, mex[15][15];
bool vis[30005];
void init(int c, int t) {
	testid = c;
}
int cmex(vc<int>& p, int l, int r)
{
	for(int i=0;i<=r-l+1;i++)
	{
		vis[i] = 0;
	}
	for(int i=l;i<=r;i++)
	{
		vis[p[i]] = 1;
	}
	for(int i=0;;i++)
	{
		if(!vis[i])
		{
			return i;
		}
	}
}
std::vector<int> perm(int n) {
	if(testid == 1 || testid == 2 || testid == 3)
	{
		for(int i=0;i<n;i++)
		{
			for(int j=i;j<n;j++)
			{
				mex[i][j] = query(i, j);
			}
		}
		vc<int> p(n);
		for(int i=0;i<n;i++)
		{
			p[i] = i;
		}
		do {
			bool fg = 1;
			for(int i=0;i<n&&fg;i++)
			{
				for(int j=i;j<n;j++)
				{
					if(cmex(p, i, j) != mex[i][j])
					{
						fg = 0;
						break;
					}
				}
			}
			if(fg)
			{
				return p;
			}
		} while(next_permutation(all(p)));
	}
	if(testid == 9 || testid == 10)
	{
		for(int i=0;i<n;i++)
		{
			vis[i] = 0;
		}
		vc<int> r(n);
		vis[0] = 1;
		int lst = 1;
		for(int i=1;i<n;i++)
		{
			int x = query(0, i);
			if(x != lst)
			{
				r[i] = lst;
				vis[lst] = 1;
			}
			lst = x;
		}
		int cur = 1;
		for(int i=1;i<n;i++)
		{
			if(!r[i])
			{
				while(vis[cur])
				{
					cur++;
				}
				r[i] = cur;
				vis[cur] = 1;
			}
		}
		return r;
	}
	if(testid == 11 || testid == 12)
	{
		int l = -1, r = n - 1;
		while(r - l > 1)
		{
			int mid = l + r >> 1;
			if(query(0, mid))
			{
				r = mid;
			}
			else
			{
				l = mid;
			}
		}
		vc<int> v(n);
		int lst = 0;
		bool d = 1;
		l = r;
		while(lst < n - 1)
		{
			if(d)
			{
				int x = query(l, n - 1);
				if(x == lst + 1)
				{
					d = 0;
				}
				else
				{
					while(1)
					{
						r++;
						v[r] = ++lst;
						if(lst + 1 == x)
						{
							break;
						}
					}
				}
			}
			if(!d)
			{
				int x = query(0, r);
				while(1)
				{
					l--;
					v[l] = ++lst;
					if(lst + 1 == x)
					{
						break;
					}
				}
			}
			d = !d;
		}
		return v;
	}
	int l = -1, r = n - 1;
	while(r - l > 1)
	{
		int mid = l + r >> 1;
		if(query(0, mid))
		{
			r = mid;
		}
		else
		{
			l = mid;
		}
	}
	vc<int> v(n);
	l = r;
	int lst = 1;
	bool d = 1;
	vc<pii> seg;
	for(int i=0;i<n;i++)
	{
		vis[i] = 0;
	}
	while(l || r < n - 1)
	{
		if(d)
		{
			int x = query(l, n - 1);
			if(x == lst)
			{
				d = 0;
			}
			else
			{
				int lstp = r;
				while(1)
				{
					r++;
					int y = query(l, r);
					if(y != lst)
					{
						v[r] = lst;
						vis[lst] = 1;
						lst = y;
						if(lstp != r - 1)
						{
							seg.psbk({lstp + 1, r - 1});
						}
						lstp = r;
						if(y == x)
						{
							break;
						}
					}
				}
			}
		}
		if(!d)
		{
			int x = query(0, r);
			int lstp = l;
			while(1)
			{
				l--;
				int y = query(l, r);
				if(y != lst)
				{
					v[l] = lst;
					vis[lst] = 1;
					lst = y;
					if(lstp != l + 1)
					{
						seg.psbk({lstp - 1, l + 1});
					}
					lstp = l;
					if(y == x)
					{
						break;
					}
				}
			}
		}
		d = !d;
	}
	int cur = 1;
	for(pii i : seg)
	{
		if(i.fst <= i.scd)
		{
			for(int j=i.fst;j<=i.scd;j++)
			{
				while(vis[cur])
				{
					cur++;
				}
				v[j] = cur;
				vis[cur] = 1;
			}
		}
		else
		{
			for(int j=i.fst;j>=i.scd;j--)
			{
				while(vis[cur])
				{
					cur++;
				}
				v[j] = cur;
				vis[cur] = 1;
			}
		}
	}
	return v;
}
