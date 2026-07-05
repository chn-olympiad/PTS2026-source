#include "perm.h"
#include<cstdio>
void init(int c, int t) {
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
//	while(t--)
//	{
//		int n;
//		scanf("%d",&n);
//		perm(n);
//	}
    return;
}

int ef1(int l,int r,int x,int ed)
{
	while(l<r)
    {
    	int mid=(l+r)>>1;
    	if(query(mid,ed)>x)
    	{
    		if(l==mid) break;
    		l=mid;
		}
		else r=mid-1;
	}
	return l;
}
int ef2(int l,int r,int x,int st)
{
	while(l<r)
	{
		int mid=(l+r)>>1;
		if(query(st,mid)>x)
		{
			r=mid;
		}
		else l=mid+1;
	}
	return l;
}
std::vector<int> perm(int n) {
	const int N=3e4+2;
	std::vector<int> ans(n+3);
	bool bz[N];
	for(int i=0;i<n;i++)
		bz[i]=0,ans[i]=-1;
    int l=0,r=n-1;
    while(l<r)
    {
//    	printf("%d %d\n",l,r);
    	int mid=(l+r)>>1;
    	if(query(l,mid)>0)
    	{
    		r=mid;
		}
		else l=mid+1;
	}
//	printf("  %d\n",l);
	if(l)
	{
		int tmp=query(l,n-1);
		ans[0]=tmp;
		bz[tmp]=1;
	}
	if(l!=n-1)
	{
		int tmp=query(0,l);
		ans[n-1]=tmp;
		bz[tmp]=1;
	}
	ans[l]=0;
	r=l;
	for(int i=1;i<n;i++)
	{
//		printf("%d  %d %d\n",i,l,r);
		if(i>1)
		{
			int tmp=query(l,r);
			if(tmp>i)
			{
				if(r-l+1==i+1)
				{
					for(int j=l;j<=r;j++)
					{
						if(ans[j]==-1)
						{
							ans[j]=i;
							break;
						}
					}
				}
				else break;
				continue;
			}
		}
		int pos=ef1(0,l-1,i,r);
		if(pos)
		{
			ans[pos]=i;
			l=std::min(l,pos);
			r=std::max(r,pos);
			bz[i]=1;
			continue;
		}
		else
		{
			pos=ef2(r+1,n-1,i,l);
			if(pos)
			{
				ans[pos]=i;
				l=std::min(l,pos);
				r=std::max(r,pos);
				bz[i]=1;
				continue;
			}
		}
	}
	int wz=1;
	for(int i=0;i<n;i++)
	{
		if(ans[i]!=-1) continue;
		while(wz<n&&bz[wz]) wz++;
//		printf("%d %d\n",i,wz);
		bz[wz]=1;
		if(wz<n) ans[i]=wz;
	}
//	for(int i=0;i<n;i++)
//		printf("%d %d\n",i,ans[i]);
    return ans;
}
