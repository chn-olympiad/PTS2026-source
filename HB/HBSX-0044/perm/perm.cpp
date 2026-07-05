#include "perm.h"
#include <queue> 
//int query(int l,int r);
int how=0;
void init(int c,int t)
{
    how=c;
    return ;
}

std::vector<int> perm(int n)
{
    std::queue<int> q;
    std::vector<int> f(n);
    for (auto &k:f) k=-1;
	int l=0,r=n-1,last=n;
	f[l]=query(1,n-1),f[r]=query(0,n-2);
	while (l+1<=r-1)
	{
		if (f[l]>f[r])
		{
			for (int i=f[l]+1;i<last;i++) q.push(i);
			int t=f[l];
			last=t;
			l++;
			int c=query(++l,r);
			while (c==t && l<r)
			{
				f[l-1]=q.front();
				q.pop();
				c=query(++l,r);
			}
			if (c!=t) f[l-1]=c;
			else f[l-1]=q.front(),q.pop();
			l--;
		}
		else
		{
			for (int i=f[r]+1;i<last;i++) q.push(i);
			int t=f[r];
			last=t;
			r--;
			int c=query(l,--r);
			while (c==t && l<r)
			{
				f[r+1]=q.front();
				q.pop();
				c=query(l,--r);
			}
			if (c!=t) f[r+1]=c;
			else f[r+1]=q.front(),q.pop();
			r++;
		}
	}
    return f;
}
