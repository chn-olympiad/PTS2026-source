#include "perm.h"
#include <map>

void init(int c, int t) {
    return;
}

const int N = 30005;
bool pd[N];
std::map<int,bool>mp[N];
std::map<int,int>qr[N];

int Find(int n,int fix,int l,int r,int x,int op)
{
	int qry = n,mid;
	if(!op)
	{
		if(!mp[fix][r])
		{
			qr[fix][r] = query(fix,r);
			mp[fix][r] = 1;
		}
		if(qr[fix][r] <= x) return -1;
		while(l < r)
		{
			mid = (l + r)>>1;
			if(!mp[fix][mid])
			{
				qr[fix][mid] = query(fix,mid);
				mp[fix][mid] = 1;
			}
			qry = qr[fix][mid];
			if(qry > x) r = mid;
			else l = mid + 1;
		}
		return r;
	}
	else
	{
		if(!mp[l][fix])
		{
			qr[l][fix] = query(l,fix);
			mp[l][fix] = 1;
		}
		if(qr[l][fix] <= x) return -1;
		while(l < r)
		{
			mid = (l + r + 1)>>1;
			if(!mp[mid][fix])
			{
				qr[mid][fix] = query(mid,fix);
				mp[mid][fix] = 1;
			}
			qry = qr[mid][fix];
			if(qry > x) l = mid;
			else r = mid - 1;
		}
		return l;
	}
}

std::vector<int> perm(int n) {
	std::vector<int>ans(n);
	for(int i = 0;i < n;i++)
	{
		pd[i] = 0;
		mp[i].clear();
		qr[i].clear();
	}
	qr[0][n - 1] = n;
	mp[0][n - 1] = 1;
	int L,R,x = 1;
	R = L = Find(n,0,0,n - 1,0,0);
	ans[L] = 0;
	pd[L] = 1;
	while(x < n)
	{
		int l = L,r = R;
		bool flag = 0;
		l--;
		if(l >= 0)
		{
			l = Find(n,R,0,l,x,1);
			if(l != -1)
			{
				ans[l] = x;
				pd[l] = 1;
				flag = 1;
			}
		}
		if(!flag)
		{
			l = L;
			r++;
			r = Find(n,L,r,n - 1,x,0);
			if(r != -1)
			{
				ans[r] = x;
				pd[r] = 1;
				flag = 1;
			}
		}
		if(!mp[l][r])
		{
			qr[l][r] = query(l,r);
			mp[l][r] = 1;
		}
		while(++x < qr[l][r])
		{
			for(int i = l;i <= r;i++)
			{
				if(!pd[i])
				{
					ans[i] = x;
					pd[i] = 1;
					break;
				}
			}
		}
		L = l;
		R = r;
	}
    return ans;
}
