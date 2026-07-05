#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+10;
int n,T,d[N],dep[N],stok[N][25];
vector<int>G[N];
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1;
	for(auto v:G[u])
	{
		if(v==fa)continue;
		stok[v][0]=u;
		for(int i=1;i<=20;i++)stok[v][i]=stok[stok[v][i-1]][i-1];
		dfs(v,u);
	}
}
int LCA(int u,int v)
{
	if(dep[u]<dep[v])swap(u,v);
	int cnt=dep[u]-dep[v];
	for(int i=20;i>=0;i--)
	{
		if(cnt>=(1<<i))
		{
			cnt-=(1<<i);
			u=stok[u][i];
		}
	}
	if(u==v)return v;
	for(int i=20;i>=0;i--)
	{
		if(stok[u][i]!=stok[v][i])
		{
			u=stok[u][i];
			v=stok[v][i];
		}
	}
	return stok[u][0];
}
void solve()
{
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
		d[u]++,d[v]++;
	}
	int flagA=0;
	for(int i=1;i<=n;i++)
	{
		if(d[i]==n-1)
		{
			flagA=i;
			break;
		}
	}
	int T;cin>>T;
	if(flagA)
	{
		while(T--)
		{
			int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
			ox=1-ox;
			oy=1-oy; 
			if(ox)
			{
				if(oy)
				{
			        if(s!=flagA && t!=flagA)
					{
						if(r>=3)cout<<"1\n";
						else cout<<"0\n";
					}
					else
					{
						if(s==flagA && t==flagA)
						{
							cout<<"1\n";
						}
						else if(s==flagA)
						{
							if(r>=2)cout<<"1\n";
							else cout<<"0\n";
						}
						else if(t==flagA)
						{
							if(r>=2)cout<<"1\n";
							else cout<<"0\n";
						}
						else
						{
							if(r>=3)cout<<"1\n";
							else cout<<"0\n";
						}
					}
				}
				else
				{
					if(s==flagA)
					{
						if(t==flagA)
						{
							cout<<"1\n";
						}
						else
						{
							if(r>=2)cout<<"2\n";
							else cout<<"1\n";
						}
					}
					else
					{
						if(t==flagA)
						{
							if(r>=2)cout<<"2\n";
							else cout<<"1\n";
						}
						else
						{
							if(r>=3)cout<<"3\n";
							else if(r>=2)cout<<"2\n";
							else cout<<"1\n";
						}
					}
				}
			}
			else 
			{
				if(oy)
				{
					if(t==flagA)
					{
						if(s==flagA)
						{
							cout<<"1\n";
						}
						else
						{
							if(r>=2)cout<<"2\n";
							else cout<<"1\n";
						}
					}
					else
					{
						if(s==flagA)
						{
							if(r>=2)cout<<"2\n";
							else cout<<"1\n";
						}
						else
						{
							if(r>=3)cout<<"3\n";
							else if(r>=2)cout<<"2\n";
							else cout<<"1\n";
						}
					}
				}
				else
				{
					if(s==flagA)
					{
						if(t==flagA)
						{
							cout<<"1\n";
						}
						else
						{
							if(r>=2)cout<<"4\n";
							else cout<<"2\n";
						}
					}
					else
					{
						if(t==flagA)
						{
							if(r>=2)cout<<"4\n";
							else cout<<"2\n";
						}
						else
						{
							if(r>=3)cout<<"9\n";
							else if(r>=2)cout<<"7\n";
							else cout<<"3\n";
						}
					}
				}
			}
		}
		return ;
	}
	dfs(1,0);
	while(T--)
	{
		int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
		if(r==1)
		{
			ox=1-ox;
			oy=1-oy;
			if(ox)
			{
				if(oy)
				{
					if(s!=t)cout<<"0\n";
					else cout<<"1\n";
				}
				else cout<<"1\n";
			}
			else 
			{
				if(oy)cout<<"1\n";
				else
				{
					int u=s,v=t;
					cout<<dep[u]+dep[v]-2*dep[LCA(u,v)]+1<<"\n";
				}
			}
			continue;
		}
	}
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int C;cin>>C;
	solve();
	return 0;
}
