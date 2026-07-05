/*
∑¿Œ±±Í ∂£∫JZOI:zhw ^_^
*/
#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,qq;
map<pair<int,int>,int> mp;
struct node{
	int sz,op;
}t[N];
vector<int> vc[N],qs,qt;
queue<int> q;
void dfs(int u,int fa)
{
	t[u].op=u;
	t[u].sz=1;
	for(int v:vc[u])
	{
		if(v==fa) continue;
		dfs(v,u);
		t[u].sz+=t[v].sz;
	}
}
bool cmp(node x,node y)
{
	return x.sz>y.sz;
}
int dis[N];
void bfs(int s,int t)
{
	for(int i=1;i<=n;i++) dis[i]=-1;
	while(!q.empty()) q.pop();
	dis[s]=0;
	q.push(s);
	while(!q.empty())
	{
		int u=q.front();
		q.pop();
		if(u==t) return ;
		for(int v:vc[u])
		{
			if(dis[v]==-1)
			{
				dis[v]=dis[u]+1;
				q.push(v);
			}
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int c;
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		vc[u].push_back(v);
		vc[v].push_back(u);
	}
	t[0].sz=-1;
	for(int i=1;i<=n;i++)
	{
		dfs(i,-1);
		sort(t+1,t+n+1,cmp);
		for(int j=1;j<=n;j++)
		{
			if(t[j].sz==t[j-1].sz) mp[{i,t[j].op}]=mp[{i,t[j-1].op}];
			else mp[{i,t[j].op}]=j;
		}
		/*for(int j=1;j<=n;j++)
		{
			cout<<mp[{i,j}]<<" ";
		}
		cout<<"\n";*/
	}
	cin>>qq;
	while(qq--)
	{
		int s,t,ox,oy,r,ans=0;
		cin>>s>>t>>ox>>oy>>r;
		qs.clear();
		qt.clear();
		if(ox==0) qs.push_back(s);
		else
		{
			bfs(s,t);
			int u=t;
			while(u!=s)
			{
				qs.push_back(u);
				for(int v:vc[u])
				{
					if(dis[v]==dis[u]-1)
					{
						u=v;
						break;
					}
				}
			}
			qs.push_back(s);
		}
		if(oy==0) qt.push_back(t);
		else
		{
			bfs(s,t);
			int u=t;
			while(u!=s)
			{
				qt.push_back(u);
				for(int v:vc[u])
				{
					if(dis[v]==dis[u]-1)
					{
						u=v;
						break;
					}
				}
			}
			qt.push_back(s);
		}
		/*for(int i:qs) cout<<i<<" ";
		cout<<"\n";
		for(int i:qt) cout<<i<<" ";
		cout<<"\n";*/
		
		for(int u:qs)
		{
			for(int v:qt)
			{
				if(mp[{u,v}]<=r) ans++; 
			}
		}
		cout<<ans<<"\n";
	}
	return 0;
}
/*
0
3
1 2
2 3
1
1 2 1 0 2

0
6
4 2
6 3
3 4
5 1
1 3
1
2 1 1 0 4

*/
