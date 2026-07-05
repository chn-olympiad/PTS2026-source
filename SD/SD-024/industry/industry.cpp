#include<bits/stdc++.h>
using namespace std;
const int N = 2010;
struct node
{
	vector<node> v;
//	int id;
	bool friend operator <(node a,node b)
	{
		for(int i=0;i<min(a.v.size(),b.v.size());i++)
		{
			if(a.v[i]<b.v[i]) return 1;
		}
		if(a.v.size()<b.v.size())  return 1;
		return 0;
	}
};
node p[N];
vector<int> e[N];
int n,m,c;
int ans[N];
void dfs(int u,int f,vector<int> nxt)
{
	vector<int> tmp=nxt;
	tmp.push_back(u);
	for(auto i:e[u])
	{
		if(i==f) continue;
		dfs(i,u,tmp); 
	}
	for(auto i:nxt) p[i].v.push_back(p[u]);
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n>>m;
	for(int i=1;i<n;i++)
	{
		int u,v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	while(m--)
	{
		for(int i=1;i<=n;i++) p[i].v.clear();
		int s,t,o1,o2,r;
		cin>>s>>t>>o1>>o2>>r;
		vector<int> tmp;
		dfs(s,0,tmp);
		node res=p[t];
		sort(p+1,p+n+1);
		if(p[r]<p[t]) cout<<0<<'\n';
		else cout<<1<<'\n';
	}
	return 0;
}
