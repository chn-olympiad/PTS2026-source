#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=100010;
int CID,n,m;
struct problem1{
	int cnt[N];
	void solve()
	{
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			cnt[u]++,cnt[v]++;
		}
		int x;
		for(int i=1;i<=n;i++)
		{
			if(cnt[i]==n-1)
			{
				x=i;
				break;
			}
		}
//		cout<<x<<endl;
//		return;
		cin>>m;
		while(m--)
		{
			int s,t,ox,oy,r,ans;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0)
			{
				if(t==s||((s==x||t==x)&&r>1)||r>2) ans=1;
				else ans=0;
			}
			else if(ox==0||oy==0)
			{
				if(s==t) ans=1;
				else if(s==x||t==x) ans=1+(r>1);
				else ans=1+(r>1)+(r>2);
			}
//			else if(oy==0)
//			{
//				if(s==t) ans=1;
//				else if(s==x||t==x) ans=1+(r>1);
//				else ans=1+(r>1)+(r>2);
//			}
			else
			{
				if(s==t) ans=1;
				else if(s==x||t==x) ans=2+(r>1)*2;
				else ans=3+(r>1)*4+(r>2)*2;
			}
			cout<<ans<<"\n";
		}
	}
}p1;
struct problem2{
	vector<int> g[N];
	int d[N],f[N][20];
	void dfs(int u,int fa)
	{
		f[u][0]=fa;
		for(int i=1;i<=18;i++) f[u][i]=f[f[u][i-1]][i-1];
		for(int v:g[u])
		{
			if(v==fa) continue;
			d[v]=d[u]+1;
			dfs(v,u);
		}
	}
	int lca(int u,int v)
	{
		if(d[u]<d[v]) swap(u,v);
		int dep=d[u]-d[v];
		for(int i=18;i>=0;i--)
		{
			if((1<<i)<=dep)
			{
				dep-=(1<<i);
				u=f[u][i];
			}
		}
		if(u==v) return u;
		for(int i=18;i>=0;i--)
		{
			if(f[u][i]!=f[v][i])
			{
				v=f[v][i];
				u=f[u][i];
			}
		}
		return f[u][0];
	}
	void solve()
	{
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			g[u].push_back(v),g[v].push_back(u);
		}
		dfs(1,0);
		cin>>m;
		while(m--)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==0&&oy==0) cout<<(s==t)<<"\n";
			else if(ox==0||oy==0) cout<<"1\n";
			else cout<<d[s]+d[t]-2*d[lca(s,t)]+1<<"\n";
		}
	}
}p2;
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>CID>>n;
	if(CID==1)
	{
		p1.solve();
		return 0;
	}
	if(CID==2)
	{
		p2.solve();
		return 0;
	}
	return 0;
} 
