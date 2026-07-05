#include<bits/stdc++.h>
using namespace std;
int id,a,b,c,mdeg,s,t,x,y,r,out,rt,fa[200001][21],dep[200001];
vector<int>as[200001];

int solve1(int s,int t,int r)
{
	if(s==rt)
	{
		if(t==rt)return 1;
		return 2<=r;
	}
	else
	{
		if(s==t)return 1;
		else if(t==rt)return 2<=r;
		else return 3<=r;
	}
}

void dfs(int p)
{
	for(int i=0;i<(int)as[p].size();i++)
	{
		if(as[p][i]!=fa[p][0])
		{
			dep[as[p][i]]=dep[p]+1;
			fa[as[p][i]][0]=p;
			dfs(as[p][i]);
		}
	}
}

int lca(int p,int q)
{
	if(dep[p]<dep[q])swap(p,q);
	for(int i=20;i>=0;i--)
	{
		if(dep[fa[p][i]]>=dep[q])p=fa[p][i];
	}
	if(p==q)return p;
	for(int i=20;i>=0;i--)
	{
		if(fa[p][i]!=fa[q][i])
		{
			p=fa[p][i];
			q=fa[q][i];
		}
	}
	return fa[p][0];
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>id>>a;
	for(int i=1;i<a;i++)
	{
		cin>>b>>c;
		as[b].push_back(c);
		as[c].push_back(b);
		mdeg=max(mdeg,(int)as[b].size());
		mdeg=max(mdeg,(int)as[c].size());
	}
	cin>>b;
	for(int i=1;i<=a;i++)
	{
		if((int)as[i].size()==a-1)rt=i;
	}
	dep[1]=1;dfs(1);
	for(int i=1;i<=20;i++)
	{
		for(int j=1;j<=a;j++)
		{
			fa[j][i]=fa[fa[j][i-1]][i-1];
		}
	}
	for(int i=1;i<=b;i++)
	{
		cin>>s>>t>>x>>y>>r;out=0;
		if(r==1)
		{
			if(!x)
			{
				if(!y)
				{
					if(s==t)out=1;
				}
				else out=1;
			}
			else
			{
				if(!y)out=1;
				else out=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
			}
			cout<<out<<'\n';
			continue;
		}
		out=solve1(s,t,r);
		if(!x)
		{
			if(y)
			{
				if(s!=t)
				{
					out+=solve1(s,s,r);
					if(s!=rt&&t!=rt)out+=solve1(s,rt,r);
				}
			}
		}
		else
		{
			if(!y)
			{
				if(s!=t)
				{
					out+=solve1(t,t,r);
					if(s!=rt&&t!=rt)out+=solve1(rt,t,r);
				}
			}
			else
			{
				if(s!=t)
				{
					out+=solve1(s,s,r);
					out+=solve1(t,t,r);
					out+=solve1(t,s,r);
					if(s!=rt&&t!=rt)
					{
						out+=solve1(s,rt,r);
						out+=solve1(t,rt,r);
						out+=solve1(rt,t,r);
						out+=solve1(rt,s,r);
						out+=solve1(rt,rt,r);
					}
				}
			}
		}
		cout<<out<<'\n';
	}
	return 0;
}
