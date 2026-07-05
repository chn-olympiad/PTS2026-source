#include "perm.h"
bool op;
void init(int c, int t) {
	if(c>=9&&c<=10)	op=true;
    return;
}
std::vector<int> perm(int n)
{
	std::vector<int>ans;
	bool sg[30010]={};
	sg[0]=true;
	for(int i=0;i<n;i++)	ans.push_back(-1);
    int l=0,r=n-1;
    if(!op)
    {
    	while(l<r)
		{
			int mid=l+r>>1;
			int x=query(l,mid);
			if(x==0)	l=mid+1;
			else	r=mid;
		}
	}
	else	l=r=0;
	int l0=l,r0=l;
	ans[l]=0;
	if(l>=(n-1)/2)
	{
		int x=query(0,r0),lst=-1;
		for(int i=1;i<n;i++)
		{
			if(lst>i)
			{
				for(int j=l0+1;j<r0;j++)
				{
					if(ans[j]==-1)
					{
						ans[j]=i;
						sg[i]=true;
						break;
					}
				}
				continue;
			}
			if(x==i)
			{
				for(int j=r0+1;j<n;j++)
				{
					int y=query(l0,j);
					if(y!=i)
					{
						ans[j]=i;
						r0=j;
						lst=y;
						sg[i]=true;
						x=query(0,r0);
						break;
					}
				}
			}
			else
			{
				for(int j=l0-1;j>=0;j--)
				{
					int y=query(j,r0);
					if(y!=i)
					{
						sg[i]=true;
						lst=y;
						ans[j]=i;
						l0=j;
						break;
					}
				}
			}
		}
	}
	else
	{
		int x=query(l0,n-1),lst=-1;
		for(int i=1;i<n;i++)
		{
			if(lst>i)
			{
				for(int j=l0+1;j<r0;j++)
				{
					if(ans[j]==-1)
					{
						ans[j]=i;
						sg[i]=true;
						break;
					}
				}
				continue;
			}
			if(x==i)
			{
				for(int j=l0-1;j>=0;j--)
				{
					int y=query(j,r0);
					if(y!=i)
					{
						ans[j]=i;
						l0=j;
						lst=y;
						sg[i]=true;
						x=query(l0,n-1);
						break;
					}
				}
			}
			else
			{
				for(int j=r0+1;j<n;j++)
				{
					int y=query(l0,j);
					if(y!=i)
					{
						lst=y;
						ans[j]=i;
						sg[i]=true;
						r0=j;
						break;
					}
				}
			}
		}
	}
	int id=0;
	for(int i=0;i<n;i++)
	{
		while(sg[id])	id++;
		if(ans[i]==-1)	ans[i]=id++;
	}
    return ans;
}