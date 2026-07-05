#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T,ll,rr;
inline void init(const int c,const int t){C=c,T=t;return;}

inline int get(int p){if(p<rr)return p;return ll+1;}

inline vector<int> perm(int n)
{
	vector<int> ans(n,-1);
	int p=0;
	while(p<n)
	{
		int x=query(p,p);
		if(x==1)break;
	}
	ans[p]=0,ll=p,rr=p;
	for(int i=1;i<n;i++)
	{
		int x=query(ll,rr);
		if(x>i)
		{
			while(1)
			{
				p=get(p);
				if(ans[p]==-1){ans[p]=i,p++;break;}
				p++;
			}
			continue;
		}
		if(query(0,rr)>i)
		{
			int l=0,r=ll;
			while(l+1<r)
			{
				int mid=l+r>>1;
				if(query(mid,rr)>i)l=mid;
				else r=mid;
			}
			ll=l,ans[l]=i;
		}
		else{
			int l=rr,r=n-1;
			while(l+1<r)
			{
				int mid=l+r>>1;
				if(query(ll,mid)>i)r=mid;
				else l=mid;
			}
			l++;
			rr=l,ans[rr]=i;
		}
	}
	return ans;
}
//gygygygygygygygy
//200pts please!
//rp+=inf!
