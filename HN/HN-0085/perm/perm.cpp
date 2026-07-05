#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
void init(int c, int t)
{
	C=c;
	T=t;
    return;
}
unordered_map<int,int> mp;
int get(int l,int r)
{
	if(mp.count(l*100000+r))return mp[l*100000+r];
	return mp[l*100000+r]=query(l,r);
}

vector<int> work(int n)
{
	vector<int> ve(n);
	int l=0,r=n-1,now=1;
	for(int i=0;i<n;i++) ve[i]=-1;
	while(l<r)
	{
		int mid = (l+r)>>1;
		int y = get(l,mid);
		if(y==0)l=mid+1;
		else r=mid;
	}
	ve[l]=0;
	while(l>0||r<n-1)
	{	
		int y = get(0,r);
		if(y>now)
		{
			for(int i=l-1;i>=0;i--)
			{
				int y = get(i,r);
				if(y>now)
				{
					l=i;
					ve[l]=now++;
					if(now<y) for(int j=l+1;j<r;j++)
					{
						if(ve[j]==-1)
						{
							ve[j]=now++;
							if(now==y)break;
						}
					}
					break;
				}
			}
		}
		else
		{
			for(int i=r+1;i<n;i++)
			{
				int y = get(l,i);
				if(y>now)
				{
					r=i;
					ve[r]=now++;
					if(now<y) for(int j=l+1;j<r;j++)
					{
						if(ve[j]==-1)
						{
							ve[j]=now++;
							if(now==y)break;
						}
					}
					break;
				}
			}
		}
	}
	return ve;
}

vector<int> perm(int n) 
{
	vector<int> ve(n),t(n,0);
	mp.clear();
    if(C==11||C==12)
    {
		for(int i=1;i<n;i++)
		{
			int y = get(i,n-1);
			if(y==0)
			{
				ve.push_back(0);
				break;
			}
			ve.push_back(y);
			t[y]=1;
		}
		for(int i=1;i<n;i++){if(!t[i])ve.push_back(i);}
		return ve;
	}
	if(C==9||C==10)
	{
		int now=1,z=1;
		ve.resize(n);
		for(int i=1;i<n;i++)
		{
			int y = get(0,i);
			if(y>now)
			{
				ve[i]=now++;
				while(now!=y)
				{
					while(ve[z])z++;
					ve[z]=now++;
				}
			}
		}
		return ve;
	}
	if(C!=13&&C!=14&&C!=20&&C!=19)return work(n);
	int l=0,r=n-1,now=1;
	for(int i=0;i<n;i++) ve[i]=-1;
	while(l<r)
	{
		int mid = (l+r)>>1;
		int y = get(l,mid);
		if(y==0)l=mid+1;
		else r=mid;
	}
	ve[l]=0;
	while(l>0||r<n-1)
	{	
		int y = get(0,r);
		if(y>now)
		{
			int ll=0,rr=l-1;
			while(ll<rr)
			{
				int mid = (ll+rr+1)>>1;
				int y = get(mid,r);
				if(y>now)ll=mid;
				else rr=mid-1;
			}
			int y=get(ll,r);
			l=ll;
			ve[l]=now++;
			if(now<y) for(int j=l+1;j<r;j++)
			{
				if(ve[j]==-1)
				{
					ve[j]=now++;
					if(now==y)break;
				}
			}
		}
		else
		{
			int ll=r+1,rr=n-1;
			while(ll<rr)
			{
				int mid = (ll+rr)>>1;
				int y = get(l,mid);
				if(y>now)rr=mid;
				else ll=mid+1;
			}
			int y=get(l,ll);
			r=ll;
			ve[r]=now++;
			if(now<y) for(int j=l+1;j<r;j++)
			{
				if(ve[j]==-1)
				{
					ve[j]=now++;
					if(now==y)break;
				}
			}
		}
	}
	return ve;
}
//5年OI，终于总算是在考场上碰到交互题了,补药爆0啊，我没写freopen没事吧，不知道格式对不对.只有这道题能拿分啊
