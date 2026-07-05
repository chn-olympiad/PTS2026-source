#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define fi first
#define se second
using namespace std;
const int N=1e5+10;
const int inf=0x3f3f3f3f3f3f3f3f;
int c,n;
vector<int> G[N];
int fa[20][N],dep[N];
void dfs(int u,int ffa)
{
	fa[0][u]=ffa,dep[u]=dep[ffa]+1;
	for(auto v:G[u])
	{
		if(v==ffa) continue;
		dfs(v,u);
	}
}
void init()
{
	dfs(1,0);
	for(int j=1;j<20;j++)
	{
		for(int i=1;i<=n;i++) fa[j][i]=fa[j-1][fa[j-1][i]];
	}
}
int dis(int x,int y)
{
	if(x==y) return 0;
	int res=dep[x]+dep[y];
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=19;i>=0;i--)
	{
		if(dep[fa[i][x]]>=dep[y]) x=fa[i][x];
	}
	if(x==y) return res-2*dep[x];
	for(int i=19;i>=0;i--)
	{
		if(fa[i][x]!=fa[i][y]) x=fa[i][x],y=fa[i][y];
	}
	return res-2*dep[fa[0][x]];
}
void solve1()
{
	init();
	int x=1;
	for(int i=1;i<=n;i++)
	{
		if(G[i].size()==n-1)
		{
			x=i;
			break;
		}
	}
	int T;
	cin>>T;
	while(T--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int res=0;
		vector<int> sx,sy;
		if(s==t) cout<<1<<endl;
		else
		{
			if(!ox) sx.push_back(s);
			else
			{
				if(s!=x&&t!=x) sx.push_back(s),sx.push_back(t),sx.push_back(x);
				else sx.push_back(s),sx.push_back(t);
			}
			if(!oy) sy.push_back(t);
			else
			{
				if(s!=x&&t!=x) sy.push_back(s),sy.push_back(t),sy.push_back(x);
				else sy.push_back(s),sy.push_back(t);
			}
			for(auto a:sx)
			{
				for(auto y:sy) res+=(dis(a,y)+1<=r);
			}
			cout<<res<<endl;
		}
	}
}
void solve2()
{
	init();
	int T;
	cin>>T;
	while(T--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(s==t) cout<<1<<endl;
		else
		{
			if(ox&&oy) cout<<dis(s,t)+1<<endl;
			else if(ox||oy) cout<<1<<endl;
			else cout<<0<<endl;
		}
	}
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(c==1) solve1();
	if(c==2) solve2();
	return 0;
}
