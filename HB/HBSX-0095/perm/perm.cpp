#include "perm.h"
#include<cstring>
#include<queue>
#include<vector>
using namespace std;
void init(int c,int t)
{
	return;
}
vector<int> perm(int n)
{ 
	vector<int> ans;
	queue<int> q;
	int a[100005];
	memset(a,0,sizeof(a));
	int now,ls=-1;
	for(int i=1;i<n;i++)
	{
		now=query(i,n-1);
		if(ls==-1)
		{
			ls=now;
			ans.push_back(now);
			a[now]=1;
		}
		else
		{
			if(ls==now)
			{
				ans.push_back(-1);
			}
			else 
			{
				ans.push_back(now);
				ls=now;
				a[now]=1;
			}
		}
	}
	ls=query(0,n-2);
	a[ls]=1;
	ans.push_back(ls);
	for(int i=0;i<n;i++)
	{
		if(!a[i]) q.push(i);
	}
	for(int i=0;i<n;i++)
	{
		if(ans[i]==-1) 
		{
			ans[i]=q.front();
			q.pop();
		}
	}
	return ans;
}
