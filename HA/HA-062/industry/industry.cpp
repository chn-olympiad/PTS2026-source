#include<bits/stdc++.h>
#define ll long long
#define pir pair<int,int>
#define fi first
#define se second
#define mp make_pair
#define pb push_back
using namespace std;
inline int re()
{
	char c=getchar();
	int x=0,f=1;
	while(c<'0'||c>'9'){if(c=='-') f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*f;
}
int C,T;
void clear();
const int N=100010;
int n,m;
vector<int> g[N];
namespace case1
{
	int rt;
	int getans(int s,int t,int r)
	{
		if(s==t) return 1;
		else if(s==rt) return (bool)(r>=2);
		else if(t==rt) return (bool)(r>=2);
		else return (bool)(r>=3);
	}
	void solve()
	{
		for(int i=1;i<=n;i++) if(g[i].size()==n-1) rt=i;
		vector<int> vs,vt;
		int res=0;
		for(int i=1,s,t,os,ot,r;i<=m;i++)
		{
			s=re();t=re();os=re();ot=re();r=re();
			vs.clear();vt.clear();
			if(os==1)
			{
				vs.pb(s);
				if(s!=t) vs.pb(t);
				if(s!=rt&&t!=rt&&s!=t) vs.pb(rt);
			}
			else if(os==0) vs.pb(s);
			if(ot==1)
			{
				vt.pb(t);
				if(s!=t) vt.pb(s);
				if(s!=rt&&t!=rt&&s!=t) vt.pb(rt);
			}
			else if(ot==0) vt.pb(t);
			res=0;
			for(int a=0;a<vs.size();a++) for(int b=0;b<vt.size();b++)
			{
				res+=getans(vs[a],vt[b],r);
			}
			printf("%d\n",res);
		}
		return;
	}
}
namespace case2
{
	int depth[N],f[N][20];
	void dfs(int x,int fa)
	{
		depth[x]=depth[fa]+1;
		f[x][0]=fa;for(int i=1;i<=19;i++) f[x][i]=f[f[x][i-1]][i-1];
		for(int i=0;i<g[x].size();i++)
		{
			int y=g[x][i];
			if(y==fa) continue;
			dfs(y,x);
		}
		return;
	}
	int lca(int a,int b)
	{
		if(depth[a]>depth[b]) swap(a,b);
		for(int i=19;i>=0;i--) if(depth[f[b][i]]>=depth[a]) b=f[b][i];
		if(a==b) return a;
		for(int i=19;i>=0;i--) if(f[a][i]!=f[b][i]) a=f[a][i],b=f[b][i];
		return f[a][0];
	}
	int getdis(int a,int b)
	{
		int l=lca(a,b);
		return depth[a]+depth[b]-2*depth[l]+1;
	}
	void solve()
	{
		dfs(1,0);
		for(int i=1,s,t,os,ot,r;i<=m;i++)
		{
			s=re();t=re();os=re();ot=re();r=re();
			if(s==t)
			{
				printf("1\n");
				continue;
			}
			if(os==0&&ot==0) printf("0\n");
			else if(os==1&&ot==1) printf("%d\n",getdis(s,t));
			else printf("1\n");
		}
		return;
	}
}
void work()
{
	clear();
	n=re();
	for(int i=1,x,y;i<n;i++)
	{
		x=re();y=re();
		g[x].pb(y);
		g[y].pb(x);
	}
	m=re();
	if(C<=1) case1::solve();
	else case2::solve();
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	C=re();T=1;
	while(T--) work();
	return 0;
}
void clear()
{
	return;
}

