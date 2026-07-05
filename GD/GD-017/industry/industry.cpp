#include <iostream>
#include <algorithm>
#include <cstdio>
#include <vector> 

using namespace std;

namespace Exber
{

const int S=100005;

int n,m;
vector<int> g[S];

namespace subA
{
	inline void doit(int rt)
	{
		auto f=[&](int x,int y){
			if(x==y) return 1;
			if(x==rt) return 2;
			if(y==rt) return 2;
			return 3;
		};
		auto getvec=[&](int s,int t,int o){
			vector<int> res={s};
			if(o==1&&t!=s)
			{
				res.push_back(t);
				if(s!=rt&&t!=rt) res.push_back(rt);
			}
			return res;
		};
		cin>>m;
		while(m-->0)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> vx=getvec(s,t,ox),vy=getvec(t,s,oy);
			int ans=0;
			for(int x:vx) for(int y:vy) ans+=(f(x,y)<=r);
			cout<<ans<<'\n';
		}
	}
}

namespace sub2
{
	const int S=2005,BS=25;
	int dep[S],dd[S],fat[S][BS];
	vector<int> f[S];
	int idx[S],rk[S][S];
	void dfs(int u,int fa)
	{
		dep[u]=dep[fa]+1;
		fat[u][0]=fa;
		for(int i=1;i<=BS-3;i++) fat[u][i]=fat[fat[u][i-1]][i-1];
		for(int v:g[u]) if(v!=fa) dfs(v,u); 
	}
	inline int lca(int x,int y)
	{
		if(dep[x]<dep[y]) swap(x,y);
		for(int i=BS-3;i>=0;i--)
			if(dep[fat[x][i]]>=dep[y]) x=fat[x][i];
		if(x==y) return x;
		for(int i=BS-3;i>=0;i--)
			if(fat[x][i]!=fat[y][i]) x=fat[x][i],y=fat[y][i];
		return fat[x][0];
	}
	inline bool cmp(int x,int y)
	{
		int sx=f[x].size(),sy=f[y].size();
		for(int i=0;i<sx&&i<sy;i++)
			if(f[x][i]!=f[y][i]) return f[x][i]>f[y][i];
		return sx>sy;
	}
	inline bool same(int x,int y)
	{
		int sx=f[x].size(),sy=f[y].size();
		if(sx!=sy) return false;
		bool res=true;
		for(int i=0;i<sx&&res;i++) res&=f[x][i]==f[y][i];
		return res;
	}
	void dfs2(int u,int fa)
	{
		dd[u]=dd[fa]+1;
		vector<int> son;
		for(int v:g[u]) if(v!=fa) dfs2(v,u),son.push_back(v);
		sort(son.begin(),son.end(),cmp);
		int msk=-(n-dd[u]+1);
		for(int v:son)
		{
			for(int x:f[v]) f[u].push_back(x);
			f[u].push_back(msk);
		}
	}
	inline void doit()
	{
		dfs(1,0);
		for(int i=1;i<=n;i++)
		{
			for(int j=1;j<=n;j++) f[j].clear();
			dfs2(i,0);
			for(int j=1;j<=n;j++) idx[j]=j;
			sort(idx+1,idx+n+1,cmp);
			rk[i][idx[1]]=1;
			for(int j=2;j<=n;j++)
			{
				if(same(idx[j],idx[j-1])) rk[i][idx[j]]=rk[i][idx[j-1]];
				else rk[i][idx[j]]=j;
			}
		}
		auto getvec=[&](int s,int t,int o){
			vector<int> res;
			if(o==0) res.push_back(s);
			else
			{
				int l=lca(s,t);
				while(s!=l) res.push_back(s),s=fat[s][0];
				while(t!=l) res.push_back(t),t=fat[t][0];
				res.push_back(l);
			}
			return res;
		};
		cin>>m;
		while(m-->0)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			vector<int> vx=getvec(s,t,ox),vy=getvec(t,s,oy);
			int ans=0;
			for(int x:vx) for(int y:vy) ans+=(rk[x][y]<=r);
			cout<<ans<<'\n';
		}
	}
}

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	int c;
	cin>>c;
	cin>>n;
	for(int i=1;i<=n-1;i++)
	{
		int x,y;
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	{
		int r=-1;
		for(int i=1;i<=n;i++) if(g[i].size()==n-1) r=i;
		if(r!=-1) return subA::doit(r),0;
	}
	sub2::doit();
	return 0;
}

}

int main(){return Exber::main();}
