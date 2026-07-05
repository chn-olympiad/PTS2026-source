#include<bits/stdc++.h>
using namespace std;
const int N=2005;
int n,m;
vector<int> g[N],s[N][N];
int a[N][N];
bool operator<(const vector<int> &x,const vector<int> &y)
{
	int len=min(x.size(),y.size());
	for(int i=0;i<len;i++)
	{
		if(x[i]!=y[i])return x[i]<y[i];
	}
	return x.size()<y.size();
}
void dfs(int u,int fa,int rt)
{
	s[rt][u].push_back(u);
	for(int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if(v!=fa)
		{
			dfs(v,u,rt);
			for(int j=0;j<s[rt][v].size();j++)s[rt][u].push_back(s[rt][v][j]);
		}
	}
	sort(s[rt][u].begin(),s[rt][u].end());
	return;
}
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	cin>>n;
	for(int i=1;i<=n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	for(int i=1;i<=n;i++)
	{
		dfs(i,0,i);
		vector<pair<vector<int>,int> > s1;
		for(int j=1;j<=n;j++)s1.push_back(make_pair(s[i][j],j));
		sort(s1.begin(),s1.end());
		for(int j=0;j<s1.size();j++)a[i][s1[j].second]=j;
	}
	cin>>m;
	for(int i=1;i<=m;i++)
	{
		int s,t,o1,o2,r;
		cin>>s>>t>>o1>>o2>>r;
		if(a[s][t]<=r)cout<<1<<endl;
		else cout<<0<<endl;
	}
	return 0;
}
