#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v)
{
	
	int ans=0;
	vector<vector<bool> > N;
	vector<set<int> > vv;
	vector<vector<int> > qq;
	vector<bool> ioe;
	if(1)
	{
		set<int> mod;
		for(int i=0;i<=n;i++)
			ioe.push_back(0);
		for(int i=0;i<=n;i++)
			N.push_back(ioe),vv.push_back(mod);
	}
	for(int i=0;i<m;i++)
		N[u[i]][v[i]]=1,N[v[i]][u[i]]=1;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			if(i!=j&&N[i][j])
				ans++,vv[i].insert(j),vv[j].insert(i);
	if(k==2)
	{
		report(n*(n-1)/2+min(0,-ans+p));
		while(p--)
		{
			for(int i=1;i<=n;i++)
				if(vv[i].size()>0)
				{
					vector<int> q;
					q.push_back(i);
					q.push_back(*(vv[i].begin()));
					invert(q);
					vv[*(vv[i].begin())].erase(i);
					vv[i].erase(vv[i].begin());
				}
		}
	}
	if(k>3)
	{
		ans%=k;
		ans=max(ans,k-ans);
		while(ans<=n*(n-1)/2)
			ans+=k;
		ans-=k;
		report(ans);
		return;
	}
	while(p--)
	{
		int qu=0,qv=0;
		for(int j=1;j<=n;j++)
			if(vv[j].size()==1&&!ioe[j])
			{
				if(vv[*(vv[j].begin())].size()==1)
				{
					ioe[j]=1,ioe[*(vv[j].begin())]=1;
				}
				else
				{
					qu=j;
					break;
				}
			}
		if(qu!=0)
		{
			ans-=2;
			vector<int> q;
			q.push_back(qu);
			q.push_back(*(vv[qu].begin()));
			q.push_back(*(vv[*(vv[qu].begin())].begin()));
			qq.push_back(q);
			vv[*(vv[*(vv[qu].begin())].begin())].erase(*(vv[qu].begin()));
			vv[*(vv[qu].begin())].erase(vv[*(vv[qu].begin())].begin());
			vv[*(vv[qu].begin())].erase(qu);
			vv[qu].erase(vv[qu].begin());
			continue;
		}
		for(int j=0;j<=n;j++)
			if(vv[j].size()>0)
			{
				qu=j;
				if(vv[j].size()>1)
					break;
			}
		if(vv[qu].size()>1)
		{
			ans-=2;
			vector<int> q;
			q.push_back(qu);
			q.push_back(*(vv[qu].begin()));
			q.push_back(*(vv[*(vv[qu].begin())].begin()));
			qq.push_back(q);
			vv[*(vv[*(vv[qu].begin())].begin())].erase(*(vv[qu].begin()));
			vv[*(vv[qu].begin())].erase(vv[*(vv[qu].begin())].begin());
			vv[*(vv[qu].begin())].erase(qu);
			vv[qu].erase(vv[qu].begin());
			continue;
		}
		for(int j=0;j<=n;j++)
			if(j!=qu&&j!=*(vv[qu].begin()))
			{
				qv=j;
				break;
			}
		if(qv!=0)
		{
			vector<int> q;
			q.push_back(qu);
			q.push_back(*(vv[qu].begin()));
			q.push_back(qv);
			qq.push_back(q);
			vv[qv].insert(*(vv[qu].begin()));
			vv[*(vv[qu].begin())].insert(qv);
			vv[*(vv[qu].begin())].erase(qu);
			vv[qu].erase(vv[qu].begin());
			continue;
		}
		break;
	}
	report(n*(n-1)/2-ans);
	for(unsigned int i=0;i<qq.size();i++)
		invert(qq[i]);
	//for(int i=;i<;i++)
	//	printf("F[%d]=%lld\n",i,);
}