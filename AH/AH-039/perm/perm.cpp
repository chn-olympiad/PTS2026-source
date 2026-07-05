#include "perm.h"
#include <bits/stdc++.h>
void init(int c,int t)
{
	return;
}
std::vector<int> perm(int n)
{
	std::map<std::pair<int,int>,int> m;
	int l = 0, r = n-1;
	while(l<=r)
	{
		int mid = (l+r)/2;
		int res = query(l,mid);
		m[{l,mid}] = res;
		if(res==0)
			l = mid+1;
		else
			r = mid-1;
	}
	std::vector<int> p(n,-1);
	p[l] = 0;
	r = l;
	int cnt = 0;
	for(int i=1;i<n-1;i++)
	{
		if(i<=cnt) continue;
		if(query(0,r)>i)
		{
			int tl = l;
			for(int j=20;j>=0;j--)
			{
				if(tl-(1<<j)>=0)
				{
					int ql = tl-(1<<j);
					if(m.count({ql,r}) && m[{ql,r}]==i)
						tl = ql;
					else if(m.count({ql,r})==0)
					{
						int res = query(ql,r);
						m[{ql,r}] = res;
						if(res==i)
							tl = ql;
					}
				}
			}
			l = tl-1;
			p[l] = i;
			cnt++;
			int res = query(l,r)-1;
			for(int j=l;j<=r;j++)
				if(p[j]==-1 && cnt<res)
					p[j] = ++cnt;
		}
		else
		{
			int tr = r;
			for(int j=20;j>=0;j--)
			{
				if(tr+(1<<j)<n)
				{
					int qr = tr+(1<<j);
					if(m.count({l,qr}) && m[{l,qr}]==i)
						tr = qr;
					else if(m.count({l,qr})==0)
					{
						int res = query(l,qr);
						m[{l,qr}] = res;
						if(res==i)
							tr = qr;
					}
				}
			}
			r = tr+1;
			p[r] = i;
			cnt++;
			int res = query(l,r)-1;
			for(int j=l;j<=r;j++)
				if(p[j]==-1 && cnt<res)
					p[j] = ++cnt;
		}
	}
	for(int i=0;i<n;i++)
		if(p[i]==-1)
			p[i] = n-1;
	return p;
}
