#include<iostream>
#include<cstdio>
#include<algorithm>
#include<bitset>
#include<vector>
#include<climits>
#include<queue>
#include<map>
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
struct edge
{
	int v,next;
}e[N<<1];
int head[N],cnt;
inline void tdd(int u,int v)
{
	e[++cnt]={v,head[u]},head[u]=cnt;
	e[++cnt]={u,head[v]},head[v]=cnt;
}
struct node
{
	int t,r,id,o1,o2;
};
int w[N],fa[N],ans[N],deg[N];
vector<int> vew[N];
vector<node> q[N];
map<vector<int>,int> mp;
void dfs(int u,int f)
{
	fa[u]=f;
	for (rnt i=head[u];i;i=e[i].next)
	{
		int v=e[i].v;
		if (v==f) continue;
		dfs(v,u),deg[u]++;
	}
}
int cmp(int a,int b)
{
	for (rnt i=0;i<min((int)vew[a].size(),(int)vew[b].size());i++)
	{
		if (vew[a][i]>vew[b][i]) return 1;
		else return -1;
	}
	if (vew[a].size()>vew[b].size()) return 1;
	else if (vew[b].size()>vew[a].size()) return -1;
	else return 0;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
//	freopen("xx.txt","r",stdin);
//	freopen("xxx.txt","w",stdout);
	int c=read(),n=read(),m,cnt=1;
	for (rnt i=1,u,v;i<n;i++) u=read(),v=read(),tdd(u,v);
	m=read();
	if (c==1)
	{
		int p;
		for (rnt u=1;u<=n;u++)
		{
			for (rnt i=head[u];i;i=e[i].next)
			{
				int v=e[i].v;
				deg[u]++;
			}
			if (deg[u]==n-1) p=u;
		}
		for (rnt i=1,s,t,o1,o2,r;i<=m;i++) s=read(),t=read(),o1=read(),o2=read(),r=read(),q[s].emplace_back(node{t,r,i,o1,o2});
		for (rnt i=1;i<=n;i++)
		{
			for (auto x:q[i])
			{
				if (x.o1 && x.o2)
				{
					if (i==x.t)
						ans[x.id]=1;
					else
						if (i==p || x.t==p)
						{
							if (x.r>=2) ans[x.id]+=2;
							else if (x.r==1) ans[x.id]+=1;
							if (x.r>=2) ans[x.id]+=2;
							else if (x.r==1) ans[x.id]+=1;
						}
						else
						{
							if (x.r>=3) ans[x.id]+=3;
							else if (x.r==2) ans[x.id]+=2;
							else if (x.r==1) ans[x.id]+=1;
							if (x.r>=3) ans[x.id]+=3;
							else if (x.r==2) ans[x.id]+=2;
							else if (x.r==1) ans[x.id]+=1;
							if (x.r>=2) ans[x.id]+=3;
							else if (x.r==1) ans[x.id]+=1;
						}
				}
				if (x.o1 && !x.o2)
				{
					if (i==x.t)
						ans[x.id]=1;
					else
						if (i==p || x.t==p)
						{
							ans[x.id]+=1;
							if (x.r>=2) ans[x.id]+=1;
						}
					else
					{
						if (x.r>=3) ans[x.id]+=1;
						if (x.r>=2) ans[x.id]+=1;
						ans[x.id]+=1;
					}
				}
				if (!x.o1 && x.o2)
				{
					if (i==x.t)
						ans[x.id]=1;
					else
						if (i==p || x.t==p)
						{
							ans[x.id]+=1;
							if (x.r>=2) ans[x.id]+=1;
						}
					else
					{
						if (x.r>=3) ans[x.id]+=3;
						else if (x.r==2) ans[x.id]+=2;
						else ans[x.id]+=1;
					}
				}
				if (!x.o1 && !x.o2)
				{
					if (i==p)
					{
						if (x.r>=2) ans[x.id]=1;
						else if (x.t==p) ans[x.id]=1;
					}
					else
					{
						if (x.r>=3) ans[x.id]=1;
						else if (x.t==p && x.r==2) ans[x.id]=1;
						else if (x.t==i && x.r==1) ans[x.id]=1;
					}
				}

			}
		}
		for (rnt i=1;i<=m;i++) cout<<ans[i]<<"\n";
	}
	if (c>=5 && c<=6)
	{
		for (rnt i=1,s,t,o1,o2,r;i<=m;i++) s=read(),t=read(),o1=read(),o2=read(),r=read(),q[s].emplace_back(node{t,r,i});
		
		for (rnt i=1,u;i<=n;i++)
			if (!q[i].empty())
			{
				dfs(i,0),cnt=1,mp.clear();
				queue<int> qs;
				vector<int> ve;
				for (rnt i=1;i<=n;i++)
					if (!deg[i])
						qs.emplace(i),w[i]=1,vew[i].emplace_back(w[i]);
				while (!qs.empty())
				{
					while (!qs.empty())
					{
						u=qs.front(),qs.pop();
						vew[fa[u]].insert(vew[fa[u]].end(),vew[u].begin(),vew[u].end());
						sort(vew[fa[u]].begin(),vew[fa[u]].end());
						while (vew[fa[u]].size()>2000) vew[fa[u]].pop_back();
						if (!(--deg[fa[u]])) ve.emplace_back(fa[u]);
					}
					if (ve.empty()) continue;
					for (rnt i=0;i<(int)ve.size();i++)
					{
						int p=i;
						for (rnt j=i+1;j<(int)ve.size();j++)
							if (cmp(ve[j],ve[p])==1)
								p=j;
						swap(ve[p],ve[i]);
					}
					for (rnt i=ve.size()-1;i>=0;i--) 
						if (mp.find(vew[ve[i]])==mp.end())
							w[ve[i]]=++cnt,qs.emplace(ve[i]);
					ve.clear();
				}
				for (auto x:q[i]) ans[x.id]=(cnt-w[x.t]+1<=x.r);
			}
		for (rnt i=1;i<=m;i++) cout<<ans[i]<<"\n";
	}
	
	return 0;
}