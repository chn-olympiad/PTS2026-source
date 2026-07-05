#include<bits/stdc++.h>
#include "perm.h"
#define lowbit(x) (x&(-x))
using namespace std;
int id,bz[30005],fx[30005];
void init(int c,int t){id=c;}
struct AC
{
	int l,r;
	int w;
}ts[30005];
int tt,N;
bool cmp(AC a,AC b)
{
	return a.r<b.r;
}
struct BIT
{
	int tr[30005];
	void add(int x,int y)
	{
		x++;
		for(int i=x;i<=N;i+=lowbit(i)) tr[i]+=y;
	}
	int find(int x)
	{
		x++;
		int p=0;
		for(int i=x;i;i-=lowbit(i)) p+=tr[i];
		return p;
	}
}t;
vector<int> perm(int n)
{
	memset(t.tr,0,sizeof(t.tr)),N=n;
	tt=0;
	vector<int> q(n);
	for(int i=0;i<n;i++) q[i]=fx[i]=-1;
	int l=0,r=n-1,ans=-1;
	if(id==9||id==10) ans=0;
	else
	{
		while(l<=r)
		{
			int mid=(l+r)/2;
			if(query(0,mid)==0) l=mid+1;
			else r=mid-1,ans=mid;
		}
	}
	q[ans]=0,t.add(ans,1);
	if(id==11||id==12)
	{
		l=ans,r=ans;
		for(int i=1;i<n;i++)
		{
			int o=query(0,r);
			if(o>i) q[l-1]=i,l--;
			else q[r+1]=i,r++;
		}
	}
	else
	{
		l=ans,r=ans;
		int mq=1;
		while(mq<n)
		{
			if(fx[mq]==-1)
			{
				int o=query(0,r);
				for(int i=mq;i<o;i++) fx[i]=0;
				fx[o]=1;
			}
			if(!fx[mq])
			{
				while(1)
				{
					l--;
					int w=query(l,r);
					if(w>mq)
					{
						q[l]=mq,t.add(l,1);
						for(int i=mq+1;i<w;i++) ts[++tt].l=l,ts[tt].r=r,ts[tt].w=i;
						mq=w;
						break;
					}
				}
			}
			else
			{
				while(1)
				{
					r++;
					int w=query(l,r);
					if(w>mq)
					{
						q[r]=mq,t.add(r,1);
						for(int i=mq+1;i<w;i++) ts[++tt].l=l,ts[tt].r=r,ts[tt].w=i;
						mq=w;
						break;
					}
				}
			}
		}
	}
	if(tt)
	{
		sort(ts+1,ts+tt+1,cmp);
		for(int i=1;i<=tt;i++)
		{
			int o=0;
			if(ts[i].l) o=t.find(ts[i].l-1);
			int l=ts[i].l,r=ts[i].r,w=0;
			while(l<=r)
			{
				int mid=(l+r)/2;
				if(t.find(mid)-o==mid-ts[i].l+1) l=mid+1;
				else r=mid-1,w=mid;
			}
			t.add(w,1),q[w]=ts[i].w;
		}
	}
	return q;
}
