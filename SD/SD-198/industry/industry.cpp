#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10; 
int n,m,dep[N];
vector<int>mxdep[N];
vector<int>e[N];
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1;
	mxdep[u].push_back(dep[u]);
	for(auto v:e[u])
	{
		if(v==fa)continue;
		dfs(v,u);
		for(auto tv:mxdep[v])
			mxdep[u].push_back(tv);
	}
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int _C_;
	cin>>_C_;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		int s,t,t1,t2,r,num=0;
		cin>>s>>t>>t1>>t2>>r;
		for(int j=1;j<=n;j++)vector<int>().swap(mxdep[j]);
		dfs(s,0);
		for(int j=1;j<=n;j++)sort(mxdep[j].begin(),mxdep[j].end());
		for(int j=1;j<=n;j++)
		{
			if(j==t)continue;
			for(int k=0;k<min(mxdep[j].size(),mxdep[t].size());k++)
			{
				if(mxdep[j][k]>mxdep[t][k])
				{
					num++;
					break;
				}
				else if(mxdep[j][k]<mxdep[t][k])break;
			}
		}
		cout<<(num<=r?1:0)<<'\n';
	}
	return 0;
}
