// Why so hard?

#include "starmap.h"
#include <bits/stdc++.h>

constexpr int N=514;
int C,n,m,k,p;
std::bitset<N> e[N];

void init(int c,int t)
{
	C=c;
}

namespace T57
{
	int a[N];
	void Main()
	{
		std::fill(a,a+n+1,0);
		for(int x=1;x<=n;x++)
		{
			for(int y=1;y<x;y++)
			{
				if(!e[y][x])
				{
					a[x]^=1;
					a[y]^=1;
				}
			}
		}
		int c=std::count(a+1,a+n+1,1);
		report(n*(n-1)/2-c);
	}
} // namespace T57

namespace T1416
{
	int a[N],b[N];
	void work(int x,int y)
	{
		// fprintf(stderr,"%d %d\n",x,y);
		std::vector<int> s;
		for(int i=2;i<n;i++)if(i!=y&&i!=x)s.push_back(i);
		std::vector<int> q=s;
		if(int(q.size())<k-1)q.push_back(1);
		if(int(q.size())<k-1)q.push_back(n);
		q.push_back(1);
		invert(q);
		q.back()=y;
		invert(q);
		q.pop_back(),q.pop_back();
		q.push_back(1),q.push_back(y),q.push_back(x);
		invert(q);
		q.back()=n;
		invert(q);
	}
	void Main()
	{
		std::fill(a,a+n+1,0);
		std::fill(b,b+n+1,0);
		// fprintf(stderr,"n=%d\n",n);
		for(int x=1;x<=n;x++)
		{
			for(int y=1;y<x;y++)
			{
				if(!e[y][x])
				{
					a[x]^=1;
					b[y]^=1;
					// fprintf(stderr,"0 ");
				}
				// else fprintf(stderr,"1 ");
			}
			fprintf(stderr,"\n");
		}
		// fprintf(stderr,"a\n");
		// for(int i=1;i<=n;i++)fprintf(stderr,"%d ",a[i]);
		// fprintf(stderr,"b\n");
		// for(int i=1;i<=n;i++)fprintf(stderr,"%d ",b[i]);
		// fprintf(stderr,"\n");
		int ca=std::count(a+1,a+n+1,1),cb=std::count(b+1,b+n+1,1);
		// fprintf(stderr,"%d %d\n",ca,cb);
		report(n*(n-1)/2-std::max(ca,cb));
		// fprintf(stderr,"!!!%d\n",n*(n-1)/2-std::max(ca,cb));
		for(int x=1;x<=n;x++)
		{
			// fprintf(stderr,"(%d)\n",x);
			for(int y=1;y<x;y++)
			{
				// fprintf(stderr,"[%d]\n",y);
				// fprintf(stderr,"*%d,%d %d: %d %d\n",x,y,int(e[y][x]),a[x],b[y]);
				if(!e[y][x]&&(!a[x]||!b[y]))
				{
					// fprintf(stderr,"%d,%d ava: %d %d\n",x,y,a[x],b[y]);
					work(x,y);
				}
			}
		}
	}
} // namespace T1416

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v)
{
	::n=n,::m=m,::k=k,::p=p;
	for(int i=0;i<=n;i++)e[i].reset();
	for(int i=0;i<m;i++)
	{
		if(u[i]>v[i])std::swap(u[i],v[i]);
		e[u[i]][v[i]]=true;
	}
	if(5<=C&&C<=7)T57::Main();
	else if(14<=C&&C<=16||C<=4)T1416::Main();
	else return report(n*(n-1)/2);
}