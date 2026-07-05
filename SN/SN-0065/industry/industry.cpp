#include<bits/stdc++.h>
using namespace std;
int n,m;
int x;
vector<int> vc[100005];
int dep[100005];
int fa[100005][22];
int cnt[100005];
void dfs(int u,int f)
{
	dep[u]=dep[f]+1;
	fa[u][0]=f;
	for(int i=1;i<=20;i++)
	{
		fa[u][i]=fa[fa[u][i-1]][i-1];
	}
	for(int i=0;i<vc[u].size();i++)
	{
		int v=vc[u][i];
		if(v==f) continue;
		dfs(v,u);
	}
}
int lca(int x,int y)
{
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=20;i>=0;i--)
	{
		if(dep[fa[x][i]]>=dep[y]) x=fa[x][i];
	}
	if(x==y) return x;
	for(int i=20;i>=0;i--)
	{
		if(fa[x][i]!=fa[y][i]) 
		{
			x=fa[x][i];
			y=fa[y][i];
		}
	}
	return fa[x][0];
}
void solve1()
{
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(s!=x&&t!=x)
		{
			if(ox==0&&oy==0)
			{
				if(r>=3) cout<<1<<endl;
				else cout<<0<<endl;
			}
			else if(ox==1&&oy==1)
			{
				if(r==1) cout<<3<<endl;
				else if(r==2) cout<<7<<endl;
				else cout<<9<<endl;
			}
			else
			{
				if(r==1) cout<<1<<endl;
				else if(r==2) cout<<2<<endl;
				else cout<<3<<endl;
			}
		}
		else if(s==x&&t==x)
		{
			cout<<1<<endl;
		}
		else
		{
			if(ox==0&&oy==0)
			{
				if(r>=2) cout<<1<<endl;
				else cout<<0<<endl;
			}
			else if(ox==1&&oy==1)
			{
				if(r==1) cout<<2<<endl;
				else cout<<4<<endl;
			}
			else
			{
				if(r==1) cout<<1<<endl;
				else cout<<2<<endl;
			}
		}
	}
}
void solve2()
{
	dfs(1,0);
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0)
		{
			if(s==t) cout<<1<<endl;
			else cout<<0<<endl;
		}
		else if(ox==1&&oy==1)
		{
			int lc=lca(s,t);
//			cout<<s<<' '<<t<<' '<<lc<<' ';
			cout<<dep[s]+dep[t]-2*dep[lc]+1<<endl;
		}
		else
		{
			cout<<1<<endl;
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++) 
	{
		int u,v;
		cin>>u>>v;
		cnt[u]++;
		cnt[v]++;
		if(cnt[u]>1) x=u;
		if(cnt[v]>1) x=v;
		vc[u].push_back(v);
		vc[v].push_back(u);
	}
	if(c==1)
	{
		solve1();
	}
	if(c==2)
	{
		solve2();
	}
	return 0;
}
