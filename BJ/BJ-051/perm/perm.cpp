#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=30010;
int cnt[N],ne[N],la[N];
int query(int l, int r);
vector<int> perm(int n)
{
	memset(cnt,0,sizeof(cnt));
	ne[0]=1;
	for(int i=1;i<=n;i++)
		ne[i]=i+1;
	la[n+1]=n;
	for(int i=1;i<=n;i++)
		la[i]=i-1;
	int f=0,l2,r2;
	while(f<n)
	{
		int l1=1,r1=n,ans1=0,ans2=0;
		if(f!=0)
		{
			int x=query(l1-1,r2-1);
			if(x>f)
			{
				r1=l2-1;
				while(l1<=r1)
				{
					int mid=(l1+r1+1)>>1;
					int y=query(mid-1,r2-1);
					if(y>f)
					{
						l1=mid+1;
						ans1=mid;
						ans2=y;
					}
					else
						r1=mid-1;
				}
				int z=f+1;
				cnt[ans1]=f;
				ne[la[ans1]]=ne[ans1];
				la[ne[ans1]]=la[ans1];
				for(int i=ne[ans1];i<=r2&&z<ans2;i=ne[i])
				{
					cnt[i]=z;
					ne[la[i]]=ne[i];
					la[ne[i]]=la[i];
					z++;
				}
				l2=ans1;
				f=ans2;
			}
			else
			{
				l1=r2+1;
				while(l1<=r1)
				{
					int mid=(l1+r1)>>1;
					int y=query(l2-1,mid-1);
					if(y>f)
					{
						r1=mid-1;
						ans1=mid;
						ans2=y;
					}
					else
						l1=mid+1;
				}
				int z=f+1;
				cnt[ans1]=f;
				ne[la[ans1]]=ne[ans1];
				la[ne[ans1]]=la[ans1];
				for(int i=la[ans1];i>=l2&&z<ans2;i=la[i])
				{
					cnt[i]=z;
					ne[la[i]]=ne[i];
					la[ne[i]]=la[i];
					z++;
				}
				f=ans2;
				r2=ans1;
			}
		}
		else
		{
			while(l1<=r1)
			{
				int mid=(l1+r1)>>1;
				if(query(l1-1,mid-1)>0)
				{
					ans1=mid;
					r1=mid-1;
				}
				else
					l1=mid+1;
			}
			cnt[ans1]=0;
			ne[la[ans1]]=ne[ans1];
			la[ne[ans1]]=la[ans1];
			l2=ans1;
			r2=ans1;
			f=1;
		}
	}
	vector<int> q;
	for(int i=1;i<=n;i++)
		q.push_back(cnt[i]);
	return q;
}
void init(int c, int t)
{
	
}
