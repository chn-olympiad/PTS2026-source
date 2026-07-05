#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int id,n,m,d[N],dep[N],f[N][20];
vector<int> g[N];
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1;
	for(int v:g[u])
	{
		if(v==fa)continue;
		f[v][0]=u;
		for(int i=1; (1<<i)<=dep[u]; i++)
			f[v][i]=f[f[v][i-1]][i-1];
		dfs(v,u);
	}
}
int LCA(int x,int y)
{
	if(dep[x]<dep[y])swap(x,y);
	for(int i=19; ~i; i--)
		if(dep[f[x][i]]>=dep[y])x=f[x][i];
	if(x==y)return x;
	for(int i=19; ~i; i--)
		if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
	return f[x][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>id>>n;
	for(int i=1; i<n; i++)
	{
		int x,y;
		cin>>x>>y;
		g[x].emplace_back(y);
		g[y].emplace_back(x);
		d[x]++,d[y]++;
	}
	if(id==1)
	{
		int k=1;
		for(int i=1; i<=n; i++)
			if(d[i]==n-1)k=i;
		cin>>m;
		while(m--)
		{
			int x,y,o1,o2,r,ans;
			cin>>x>>y>>o1>>o2>>r;
			if(x==y){cout<<"1\n";continue;}
			if(o1+o2==0)
			{
				if(x==k||y==k)ans=(r>=2);
				else ans=(r>=3);
			}
			else if(o1+o2==1)
			{
				if(x==k||y==k)ans=1+(r>=2);
				else ans=1+(r>=2)+(r>=3);
			}
			else
			{
				if(x==k||y==k)ans=2+(r>=2)*2;
				else ans=3+(r>=2)*4+(r>=3)*2;
			}
			cout<<ans<<'\n';
		}
		return 0;
	}
	else
	{
		dfs(1,0);
		cin>>m;
		while(m--)
		{
			int x,y,o1,o2,r;
			cin>>x>>y>>o1>>o2>>r;
			if(o1+o2==0)cout<<(x==y)<<'\n';
			else if(o1+o2==1)cout<<"1\n";
			else cout<<dep[x]+dep[y]-dep[LCA(x,y)]*2+1<<'\n';
		}
	}
	return 0;
}
