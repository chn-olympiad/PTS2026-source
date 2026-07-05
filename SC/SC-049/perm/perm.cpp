#include<iostream>
#include<cstdio>
#include<algorithm>
#include<bitset>
#include<vector>
#include<climits>
#include <set>
#include "perm.h"
using namespace std;
#define ll long long
#define rnt register int
#define gr getchar
#define pr putchar
#define N 500005
#define M 1000000007
inline ll read()
{
	int f=1;
	ll x=0;
	char ch=gr();
	while (ch<'0' || ch>'9') ch=='-'?f=-1,ch=gr():ch=gr();
	while (ch>='0' && ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=gr();
	return x*f;
}
std::vector<int> perm(int n)
{
	int l,r,p,w;
	set<int> st;
	bitset<30005> vis(0);
	vector<int> ans;
	ans.resize(n);
	for (rnt i=0;i<=n-1;i++) st.insert(i);
	l=0,r=n-1;
	while (l!=r)
	{
		int mid=(l+r)>>1;
		if (query(l,mid)>0) r=mid;
		else l=mid+1;
	}
	p=l,ans[p]=0,vis[0]=1,st.erase(p),l=r=p,w=1;
	for (rnt i=1;i<=n-1;i++)
		if (!vis[i])
		{
			if (query(0,r)>=i+1)
			{
				for (rnt i=l-1,x,last=w;i>=0;i--)
				{
					x=query(i,r);
					if (x^last) 
					{
						ans[i]=last,vis[last]=1,st.erase(i);
						for (rnt j=last+1,p;j<x;j++)
							if (!vis[j])
								p=*st.lower_bound(i),ans[p]=j,vis[j]=1,st.erase(p);
						l=i,w=x;break;
					}
				}
			}
			else
			{
				for (rnt i=r+1,x,last=w;i<=n-1;i++)
				{
					x=query(l,i);
					if (x^last)
					{
						ans[i]=last,vis[last]=1,st.erase(i);
						for (rnt j=last+1,p;j<x;j++)
							if (!vis[j])
								p=*prev(st.lower_bound(i)),ans[p]=j,vis[j]=1,st.erase(p);
						r=i,w=x;break;
					}
				}
			}
		}
	return ans;
}
void init(int c,int t)
{
	//你能告诉我这个函数写什么吗
}