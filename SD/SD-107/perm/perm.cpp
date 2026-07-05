#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn=3e4;
int qa[maxn+10],qb[maxn+10];
vector<int>v;
deque<int>dq;
void init(int c,int t)
{
    return;
}
vector<int>perm(int n)
{
    int i,j,ps=0,mn,mx,ans,lt,md,rt;
    for(i=n-2;i>=0;--i)
    {
    	qa[i]=query(0,i);
    	if(!qa[i])
    	{
    		ps=i+1;
    		break;
		}
	}
	for(i=1;i<=ps;++i)
		qb[i]=query(i,n-1);
	v.clear();
	while(dq.size())
		dq.pop_front();
	for(i=0;i<=n-1;++i)
		v.push_back(0);
	mn=mx=ps;
	qa[n-1]=qb[0]=n;
	for(i=1;i<=n-1;++i)
	{
		if(qa[mx]==i)
		{
			lt=mx+1;
			ans=rt=n-1;
			while(lt<rt)
			{
				md=lt+rt>>1;
				if(qa[md]==i)
					lt=md+1;
				else
				{
					rt=md;
					ans=min(ans,md);
				}
			}
			for(j=mx+1;j<=ans-1;++j)
				dq.push_back(j);
			v[ans]=i;
			mx=ans;
		}
		else if(qb[mn]==i)
		{
			ans=lt=0;
			rt=mn;
			while(lt<rt)
			{
				md=lt+rt>>1;
				if(qb[md]>i)
				{
					lt=md+1;
					ans=max(ans,md);
				}
				else rt=md;
			}
			for(j=mn-1;j>=ans+1;--j)
				dq.push_front(j);
			v[ans]=i;
			mn=ans;
		}
		else
		{
			v[dq.front()]=i;
			dq.pop_front();
		}
	}
	return v;
}
