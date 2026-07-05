#include<bits/stdc++.h>
using namespace std;
int cid,n,q;
vector<long long>g[100005];
long long deg[100005];
vector<int>px,py;
long long st[100005][25],dep[100005];
void dfs1(long long now,long long pre)
{
	for(auto nxt:g[now])
	{
		if(nxt==pre) continue;
		st[nxt][0]=now;
		dep[nxt]=dep[now]+1;
		dfs1(nxt,now);
	}
}
int lca(int u,int v)
{
	if(dep[u]<dep[v]) swap(u,v);
	int dis=dep[u]-dep[v];
	for(int i=0;(dis>>i);i++)
	{
		if((dis>>i)&1) u=st[u][i];
	}
	if(u==v) return u;
	for(int i=21;i>=0;i--)
	{
		if(st[u][i]!=st[v][i]) u=st[u][i],v=st[v][i];
	}
	return st[u][0];
}
int gd(int x,int y)
{
	return dep[x]+dep[y]-2*dep[lca(x,y)];
}
void solve2()
{
	dfs1(1,-1);
	for(int j=1;j<=21;j++)
	{
		for(int i=1;i<=n;i++) st[i][j]=st[st[i][j-1]][j-1];
	}
	cin>>q;
	while(q--)
	{
		int s,t,o1,o2,r,res=0;
		cin>>s>>t>>o1>>o2>>r;
		if(o1==1&&o2==1)
		{
			res=gd(s,t)+1;
		}
		else if(o1==1||o2==1)
		{
			res=1;
		}
		else res=(s==t);
		cout<<res<<"\n";
	}
}
int main()
{
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>cid>>n;
	for(int i=1;i<=n-1;i++)
	{
		int u,v;
		cin>>u>>v;
		deg[u]++,deg[v]++;
		g[u].push_back(v),g[v].push_back(u);
	}
	if(cid==1)
	{
//		cerr<<"OK\n";
		int rt=0;
		for(int i=1;i<=n;i++)
		{
			if(deg[i]==n-1)
			{
				rt=i;
				break;
			} 
		}
//		cerr<<"RT = "<<rt<<"\n";
		cin>>q;
		while(q--)
		{
			int s,t,o1,o2,r;
			cin>>s>>t>>o1>>o2>>r;
			px.clear(),py.clear();
			if(o1==0) px.push_back(s);
			if(o2==0) py.push_back(t);
			if(o1==1)
			{
				if(s!=rt&&t!=rt) px={s,rt,t};
				else if(s!=rt) px={s,rt};
				else if(t!=rt) px={rt,t};
				else px={rt};
			}
			if(o2==1)
			{
				if(s!=rt&&t!=rt) py={s,rt,t};
				else if(s!=rt) py={s,rt};
				else if(t!=rt) py={rt,t};
				else py={rt};
			}
			int ans=0;
			for(auto x:px)
			{
				for(auto y:py)
				{
					int res=0;
					if(x==rt) res=(y==rt?1:2);
					else
					{
						if(y==x) res=1;
						else if(y==rt) res=2;
						else res=3;
					}
					ans+=(res<=r);
				}
			}
			cout<<ans<<"\n";
		}
	}
	else if(cid==2)
	{
		solve2();
	}
	return 0;
}
/*
 * 
 * 31317 97658 1 0 2
 */
