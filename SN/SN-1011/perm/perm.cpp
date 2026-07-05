#include<bits/stdc++.h>
#include "perm.h"
#define ll int 
#define maxn 30005 
using namespace std;
ll c,T,n,a[maxn],vis[maxn];
std::vector<int> perm(int n)
{
	vector<ll> q;
	if(n<=10)
	{
		memset(a,-1,sizeof(a)); memset(vis,0,sizeof(vis)); ll l=0,r=0;
		for(int i=0;i<n;i++)
		{
			ll x=query(i,i);
			if(x==1) {a[i]=0; vis[0]=1; l=r=i; break;}
		}
		ll now=1;
		while(now<n)
		{
			for(int i=r+1;i<n;i++)
			{
				ll x=query(l,i);
				if(x>now) {a[i]=now; vis[now]=1; now=x; r=i; break;}
			}
			for(int i=l-1;i>=0;i--)
			{
				ll x=query(i,r);
				if(x>now) {a[i]=now; vis[now]=1; now=x; l=i; break;}
			}
		}
		now=0;
		for(int i=0;i<n;i++) if(a[i]==-1)
		{
			while(vis[now]) now++;
			a[i]=now; vis[now]=1;
		}
		for(int i=0;i<n;i++) q.push_back(a[i]);
		return q;
	}
	ll l=0,r=0; memset(a,-1,sizeof(a));
	if(c^9&&c^10)
	{
		ll x=0,y=n-1;
		while(x<=y)
		{
			ll mid=(x+y)>>1;
			if(query(0,mid)) l=r=mid,y=mid-1;
			else x=mid+1;
		}
	}
	a[l]=0; ll now=1; memset(vis,0,sizeof(vis)); vis[0]=1;
	while(l>0||r+1<n)
	{
		if(l&&query(0,r)>now)
		{
			ll x=0,y=l-1,tt=0;
			while(x<=y)
			{
				ll mid=(x+y)>>1,num=query(mid,r);
				if(num>now) tt=num,l=mid,x=mid+1;
				else y=mid-1;
			}
			vis[now]=1; a[l]=now; now=tt;
		}
		else if(r+1<n&&query(l,n-1)>now)
		{
			ll x=r+1,y=n-1,tt=0;
			while(x<=y)
			{
				ll mid=(x+y)>>1,num=query(mid,r);
				if(num>now) tt=num,r=mid,y=mid-1;
				else x=mid+1;
			}
			vis[now]=1; a[r]=now; now=tt;
		}
	}
	now=0;
	for(int i=0;i<n;i++) if(a[i]==-1)
	{
		while(vis[now]) now++;
		a[i]=now; vis[now]=1;
	}
	for(int i=0;i<n;i++) q.push_back(a[i]);
	return q;
}
void init(ll C,ll T) {c=C; return;}
