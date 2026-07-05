#include "perm.h"
using namespace std;
void init(int c,int t)
{
	return ;
} 
vector<int> perm(int n)
{
	vector<int> v(n); 
	set<int> s;
	int nowl=0,nowr=n-1;
	while (nowl<nowr)
	{
		int mid=nowl+nowr>>1;
		if (query(nowl,mid)>0) nowr=mid;
		else nowl=mid+1;
	}
	int now=0;
	while (now<n-1)
	{
		int k=0,l,r,f=0;
		if (nowl==0) l=nowr+1,r=n-1;
		else if (nowr==n-1) l=0,r=nowl-1,f=1;
		else
		{
			k=query(0,nowr);
			if (k>now+1) l=0,r=nowl-1,f=1;
			else l=nowr+1,r=n-1;
		}
		while (l<r)
		{
			int mid=(l+r+f)>>1;
			if (f==1)
			{
				if (query(mid,nowr)>now+1) l=mid;
				else r=mid-1;
			}
			else
			{
				if (query(nowl,mid)>now+1) r=mid;
				else l=mid+1;
			}
		}
		int lst=(f ? query(r,nowr) : query(nowl,l));
		if (f==1)
		{
			v[r]=++now;
			for (int i=r+1;i<nowl;i++) s.insert(i);
			nowl=l;
		}
		else
		{
			v[l]=++now;
			for (int i=nowr+1;i<l;i++) s.insert(i);
			nowr=r;
		}
		while (now+1<lst)
		{
			auto it=s.begin();s.erase(s.begin());
			v[*it]=++now; 
		}
	}
	return v;
}
