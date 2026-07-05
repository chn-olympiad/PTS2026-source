#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> PII;
const int N=3e4+10;
int ok[N],ans[N];
PII b[N];
map<PII,int> mp;
int fa,fb,fc;
void init(int c,int t)
{
	if(t>=11&&t<=12) fb=1;
	return;
}
int work(int l,int r)
{
	if(mp.count({l,r})) return mp[{l,r}];
	int t=query(l,r);
	mp[{l,r}]=t;
	return t;
}
vector<int> perm(int n) 
{
	mp.clear();
	for(int i=0;i<n;i++) ok[i]=0,ans[i]=-1,b[i]={0,0};
	int L,R,l=0,r=n-1,p=0;
	while(l<=r)
	{
		int mid=(l+r)>>1;
		if(work(0,mid)) r=mid-1,p=mid;
		else l=mid+1;
	}
	L=R=p,ans[p]=0;
	for(int i=1;i<n;i++)//find i
	{
		int p=-1,y=-1;
		if(fb)
		{
			if(R<n-1)
			{
				int t=work(L,R+1);
				if(t>i) p=R+1,y=t;
			}
			if(p==-1&&L)
				y=i+1,p=L-1;
		}
		else
		{
			if(R<n-1&&work(L,n-1)>i)
			{
				l=R+1,r=n-1;
				while(l<=r)
				{
					int mid=(l+r)>>1,t=work(L,mid);
					if(t>i) r=mid-1,p=mid,y=t;
					else l=mid+1;
				}
			}
			if(p==-1&&L)
			{
				l=0,r=L-1;
				while(l<=r)
				{
					int mid=(l+r)>>1,t=work(mid,R);
					if(t>i) l=mid+1,p=mid,y=t;
					else r=mid-1;
				}
			}
		}
		if(p==-1) b[i]={L,R},ok[i]=1;
		else if(y==i+1)
		{
			ans[p]=i;
			if(R<p) R=p;
			if(L>p) L=p;
		}
		else
		{
			if(R<p) R=p;
			if(L>p) L=p;
			ans[p]=i;
			for(int j=i+1;j<y;j++) b[j]={L,R},ok[j]=1;
			i=y-1;
		}
	}
	for(int i=0;i<n;i++)
	{
		if(!ok[i]) continue;
		for(int j=b[i].first;j<=b[i].second;j++)
		{
			if(ans[j]==-1) 
			{
				ans[j]=i;
				break;
			}
		}
	}
	vector<int> t;
	for(int i=0;i<n;i++) t.push_back(ans[i]);
	return t;
}
