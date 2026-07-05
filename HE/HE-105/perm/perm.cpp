#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int cc,ct,cp,cl,cr,ca,lastu;
void init(int c,int t)
{
	cc=c,ct=t;
}
//bool check(int x)
//{
//	if(x>=lastl&&x<=lastr)return false;
//	else if(x>lastr)
//	{
//		return query(lastl-1,x-1)>lasta;
//	}
//	else
//	{
//		return query(x-1,lastr-1)>lasta;
//	}
//}
vector<int>perm(int n)
{
	vector<int>ans(n,-1),vis(n,1);
	int l=1,r=n,c0=0;
	if(cc!=9&&cc!=10)
	while(l<=r)
	{
		int mid=(l+r)>>1;
		int now=query(l-1,mid-1);
		if(now>=1)
		{
			c0=mid;
			r=mid-1;
		}
		else
		{
			l=mid+1;
		}
	}
	else c0=1;
	cl=cr=c0;
	ans[c0-1]=0;
//	while(ca!=lasta)
//	{
//		lasta=ca;
//		lastl=c0,lastr=c0;
//		l=1,r=n;
//		
//	}
	ca=1;
	while(cl>1||cr<n)
	{
		if(cl==1)
		{
			lastu=cl;
			for(int i=cr+1;i<=n;i++)
			{
				cr=i;
				int now=query(cl-1,i-1);
				if(now!=ca)
				{
					ans[i-1]=ca;
					if(lastu-i==-2&&now==ca+2)
					{
						ans[i-2]=ca+1;
					}
					ca=now;
					lastu=i;
				}
			}
		}
		else if(cr==n)
		{
			lastu=cl;
			for(int i=cl-1;i>=1;i--)
			{
				cl=i;
				int now=query(i-1,cr-1);
				if(now!=ca)
				{
					ans[i-1]=ca;
					if(lastu-i==2&&now==ca+2)
					{
						ans[i]=ca+1;
					}
					ca=now;
					lastu=i;
				}
			}
		}
		else
		{
			if(cp==0)
			{
				int now=query(0,cr-1);
				if(now!=ca)
				{
					lastu=cl;
					for(int i=cl-1;i>=1;i--)
					{
						cl=i;
						int now2=query(i-1,cr-1);
						if(now2!=ca)
						{
							ans[i-1]=ca;
							if(lastu-i==2&&now==ca+2)
							{
								ans[i]=ca+1;
							}
							ca=now2;
							lastu=i;
							if(ca==now)break;
						}
					}
				}
				else
				{
					now=query(cl-1,n-1);
					lastu=cl;
					for(int i=cr+1;i<=n;i++)
					{
						cr=i;
						int now2=query(cl-1,i-1);
						if(now2!=ca)
						{
							ans[i-1]=ca;
							if(lastu-i==-2&&now==ca+2)
							{
								ans[i-2]=ca+1;
							}
							ca=now2;
							lastu=i;
							if(ca==now)break;
						}
					}
				}
			}
			else
			{
				int now=query(cl-1,n-1);
				if(now!=ca)
				{
					lastu=cl;
					for(int i=cr+1;i<=n;i++)
					{
						cr=i;
						int now2=query(cl-1,i-1);
						if(now2!=ca)
						{
							ans[i-1]=ca;
							if(lastu-i==-2&&now==ca+2)
							{
								ans[i-2]=ca+1;
							}
							ca=now2;
							lastu=i;
							if(ca==now)break;
						}
					}
				}
				else
				{
					now=query(0,cr-1);
					lastu=cl;
					for(int i=cl-1;i>=1;i--)
					{
						cl=i;
						int now2=query(i-1,cr-1);
						if(now2!=ca)
						{
							ans[i-1]=ca;
							if(lastu-i==2&&now==ca+2)
							{
								ans[i]=ca+1;
							}
							ca=now2;
							lastu=i;
							if(ca==now)break;
						}
					}
				}
			}
			cp^=1;
		}
	}
	for(int i=1;i<=n;i++)
	{
		if(ans[i-1]!=-1)
		{
			vis[ans[i-1]]=0;
		}
	}
	int j=0;
	for(int i=1;i<=n;i++)
	{
		if(ans[i-1]==-1)
		{
			while(vis[j]!=1)j++;
			ans[i-1]=j++;
		}
	}
	return ans;
}
