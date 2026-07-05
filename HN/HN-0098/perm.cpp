#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int qz[30005],hz[30005],a[30005],ll[30005],rr[30005];
set<pair<int,int> >s;
vector<pair<int,int> >v[30005];
bool vis[30005];
std::vector<int>perm(int n)
{
	hz[n]=qz[1]=n;
	int r=n,zr;
	while(r--)
	{
		hz[r]=query(0,r-1);
		if(hz[r]==0)
		{
			zr=r+1;
			break;
		}
	}
	for(int i=2;i<=zr;i++)
	{
		qz[i]=query(i-1,n-1);
	}
	for(int i=1;i<=n;i++) a[i]=-1,vis[i-1]=0;
	for(int i=zr;i<=n;i++)
	{
		if(hz[i]!=hz[i-1])
		{
			a[i]=hz[i-1];
			vis[hz[i-1]]=1;
			for(int j=hz[i-1]+1;j<hz[i];j++)
			{
				rr[j]=i-1;
			}
		}
	}
	qz[zr+1]=0;
	for(int i=zr;i>=1;i--)
	{
		if(qz[i]!=qz[i+1])
		{
			a[i]=qz[i+1];
			vis[qz[i+1]]=1;
			for(int j=qz[i+1]+1;j<qz[i];j++)
			{
				ll[j]=i+1;
			}
		}
	}
	for(int i=0;i<n;i++)
	{
		if(!vis[i])
		{
			v[ll[i]].push_back({rr[i],i});
		}
	}
	s.clear();
	for(int i=1;i<=n;i++)
	{
		for(auto j:v[i])
		{
			s.insert(j);
		}
		if(a[i]==-1)
		{
			auto it=s.begin();
			a[i]=(*it).second;
			s.erase(it);
		}
		v[i].clear();
	}
	vector<int>ans;
	ans.clear();
	for(int i=1;i<=n;i++) ans.push_back(a[i]);
	return ans;
}
void init(int c,int t)
{
	
}
