#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
using namespace std;
int c,n,FA[2001];
int rk[2001][2001];
vector <int> rktn[2001];
vector <int> g[2001];
int cmp(int u1,int u2,int *rk)
{
	priority_queue <pair<int,int> > U1,U2;
	for(int v:g[u1])
	{
		if(v==FA[u1]) continue;
		U1.push({rk[v],v});
	}
	for(int v:g[u2])
	{
		if(v==FA[u2]) continue;
		U2.push({rk[v],v});
	}
	while(!U1.empty()&&!U2.empty())
	{
		pair<int,int> v1=U1.top(),v2=U2.top();U1.pop(),U2.pop();
		if(v1.first>v2.first) return 0;
		if(v1.first<v2.first) return 2;
		for(int v:g[v1.second])
		{
			if(v==FA[v1.second]) continue;
			U1.push({rk[v],v});
		}
		for(int v:g[v2.second])
		{
			if(v==FA[v2.second]) continue;
			U2.push({rk[v],v});
		}
	}
	if(U1.empty()&&!U2.empty()) return 2;
	if(!U1.empty()&&U2.empty()) return 0;
	return 1;
}
void dfs(int u,int fa,int *rk)
{
	FA[u]=fa;
	for(int v:g[u])
	{
		if(v==fa) continue;
		dfs(v,u,rk);
		int zz1=0,zz2=0;
		vector <int> lins;
		while(zz1!=rktn[u].size()||zz2!=rktn[v].size())
		{
			if(zz1==rktn[u].size())
			{
				lins.push_back(rktn[v][zz2++]);
			}
			else if(zz2==rktn[v].size())
			{
				lins.push_back(rktn[u][zz1++]);
			}
			else if(cmp(rktn[u][zz1],rktn[v][zz2],rk)!=0)
			{
				lins.push_back(rktn[u][zz1++]);
			}
			else
			{
				lins.push_back(rktn[v][zz2++]);
			}
		}
		rktn[u]=lins;
		rk[rktn[u][0]]=1;
		for(int i=1;i<rktn[u].size();i++)
		{
			if(cmp(rktn[u][i],rktn[u][i-1],rk)==1)
			{
				rk[rktn[u][i]]=rk[rktn[u][i-1]];
			}
			else
			{
				rk[rktn[u][i]]=rk[rktn[u][i-1]]+1;
			}
		}
	}
	rktn[u].push_back(u);
	rk[u]=n;
}
void solve(int i)
{
	for(int i=1;i<=n;i++) rktn[i].clear();
	dfs(i,-1,rk[i]);
//	for(int z=1;z<=n;z++)
//	{
//		cout<<rk[i][z]<<" ";
//	}
//	cout<<"\n";
}
int father[200001][21],dep[200001];
void dfs2(int u,int fa)
{
	father[u][0]=fa;
	for(int i=1;i<=20;i++)
	{
		father[u][i]=father[father[u][i-1]][i-1];
	}
	for(int v:g[u])
	{
		if(v==fa) continue;
		dep[v]=dep[u]+1;
		dfs2(v,u);
	}
}
int getlca(int u,int v)
{
	if(dep[u]>dep[v]) swap(u,v);
	for(int i=20;i>=0;i--)
	{
		if(dep[father[v][i]]>=dep[u]) v=father[v][i];
	}
	if(u==v) return u;
	for(int i=20;i>=0;i--)
	{
		if(father[u][i]!=father[v][i])
		{
			u=father[u][i],v=father[v][i];
		}
	}
	return father[u][0];
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1,u,v;i<n;i++)
	{
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	if(c==2)
	{
		dfs2(1,-1);
		int m;
		cin>>m;
		while(m--)
		{
			int s,t,o1,o2,r;
			cin>>s>>t>>o1>>o2>>r;
			int len=dep[s]+dep[t]-2*dep[getlca(s,t)];
			if(!o1&&!o2) cout<<"1\n";
			if(o1+o2==1) cout<<len<<"\n";
			if(o1+o2==2) cout<<len*len<<"\n";
		}
		return 0;
	}
	for(int i=1;i<=n;i++)
	{
		solve(i);
	}
	int m;
	cin>>m;
	while(m--)
	{
		int s,t,o1,o2,r;
		cin>>s>>t>>o1>>o2>>r;
		int cnt=1;
		for(int i=1;i<=n;i++)
		{
			cnt+=(rk[s][i]>rk[s][t]);
		}
		cout<<(cnt<=r)<<"\n";
	}
}
/*
猎奇
相当于比较一些东西
？
合并两棵子树可以使用归并排序，由于父亲一定比儿子大，所以比较父亲时儿子已经比较完成，那就可以轻松比较了
可惜是 n^4 的
随机的话能跑过两千
bfscmp即可？
晚点来写 
*/ 
