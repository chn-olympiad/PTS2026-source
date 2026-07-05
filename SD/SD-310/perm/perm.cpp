#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int>a;
	std::vector<int>b;
	int l,r,cnt=0;
	for(int i=0;i<=n-1;i++)a.emplace_back(-1);
	for(int i=0;i<=n-1;i++)
	{
		if(query(i,i)!=0)
		{
			l=r=i;
			a[i]=0;
			break;
		}
	}
	bool ok=1;
    for(int i=1;i<=n-1;i++)
    {
    	ok=0;
    	int ll=0,rr=l-1,mid;
		while(ll<=rr)
		{
			mid=(ll+rr)/2;
			if(query(mid,r)!=i)
    		{
    			ll=mid+1;
			}
			else rr=mid-1;
		}
		if(rr==-1)ok=1;
		else a[rr]=i,l=rr;
		if(ok)
		{
			int ll=r+1,rr=n-1,mid;
			while(ll<=rr)
			{
				mid=(ll+rr)/2;
				if(query(l,mid)!=i)
	    		{
	    			rr=mid-1;
				}
				else ll=mid+1;
			}
			a[ll]=i;
			r=ll;
		}
		int mm=query(l,r);
		if(mm>i+1)
		{
			cnt=i+1;
			for(int j=l;j<=r;j++)
			{
				if(a[j]==-1 && cnt<mm)
				{
					a[j]=cnt;
					cnt++;
				}
			}
			i=mm-1;
		}
	}
	
    return a;
}

