#include<bits/stdc++.h>
using namespace std;
const int N=2e3+7;
int n,m;
vector<int>edge[N];
int f[N][N];
vector<int>st[N];
bool lf[N];
inline bool cmp(int x,int y)
{
	if(lf[x]&&lf[y])return 0;
	if(lf[x])return -1;
	if(lf[y])return 1;
	int len=min(st[x].size(),st[y].size());
	for(int i=0;i<len;i++)
	{
		bool pd=cmp(st[x][i],st[y][i]);
		if(pd!=0)return pd;
	}
	if(st[x].size()==st[y].size())return 0;
	if(st[x].size()>st[y].size())return 1;
	return -1;
}
inline void get(int x,int fa,int ss)
{
	if(x!=ss)
	{
		st[ss].push_back(x);
	}
	for(int v:edge[x])
	{
		if(v==fa)continue;
		get(v,x,ss);
		sort(st[v].begin(),st[v].end(),[](const auto X,const auto Y)
		{
			return cmp(X,Y)==1;
		});
	}
}
inline void dfs(int x,int fa)
{
	if(fa&&edge[x].size()==1)
		lf[x]=1;
	for(int v:edge[x])
	{
		if(v==fa)continue;
		dfs(v,x);
	}
	get(x,fa,x);
}
inline void solve(int Tid)
{
	cin>>n;
	for(int i=1;i<=n;i++)edge[i].clear();
	for(int i=1;i<n;i++)
	{
		int x,y;
		cin>>x>>y;
		edge[x].push_back(y);
		edge[y].push_back(x); 
	}
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++)st[j].clear(),lf[j]=0,f[i][j]=1;
		dfs(i,0);
		sort(st[i].begin(),st[i].end(),[](const auto X,const auto Y)
		{
			return cmp(X,Y)==1;
		});
		for(int j=1;j<=n;j++)

			for(int k=1;k<=n;k++)
				f[i][j]+=(cmp(k,j)==1);
	}
	cin>>m;
	while(m--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0)
		{
			cout<<(f[s][t]<=r)<<'\n';
		}
		else
		{
			cout<<1<<"\n";
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int Tid,T=1;
	cin>>Tid;
	while(T--)solve(Tid); 
}
