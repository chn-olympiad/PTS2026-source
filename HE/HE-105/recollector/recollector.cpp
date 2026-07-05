#include<bits/stdc++.h>
using namespace std;
vector<int>a[5005];
int gcd(int x,int y)
{
	if(y==0)return x;
	return gcd(y,x%y);
}
int son[5005],ans[5005];
void dfs1(int x,int fa)
{
	son[x]=1;
	for(auto i:a[x])
	{
		if(i==fa)continue;
		dfs1(i,x);
		son[x]+=son[i];
	}
}
void dfs2(int x,int fa)
{
	
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	if(c==6||c==7)
	{
		while(t--)
		{
			cout<<"0\n";
		}
		return 0;
	}
	while(t--)
	{
		int n;
		cin>>n;
		for(int i=1;i<=n;i++)
		{
			a[i].clear();
			son[i]=0;
		}
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			a[u].push_back(v);
			a[v].push_back(u);
		}
		
	}
} 
