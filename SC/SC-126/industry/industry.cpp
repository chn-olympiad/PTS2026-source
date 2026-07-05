#include <iostream>
#include <cstdio>
#include <vector>
using namespace std;
int read()
{
	char c=getchar();
	int f=1,x=0;
	while(c<'0'||c>'9')
	{
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9')
	{
		x=(x<<1)+(x<<3)+(c^'0');
		c=getchar();
	}
	return x*f;
}
void print(int x)
{
	if(x<0)
	{
		putchar('-');
		x=-x;
	}
	if(x>9) print(x/10);
	putchar(x%10+'0');
}
const int N=1e5+5;
int C,n,q,f[N][17],dep[N];
vector<int> e[N];
void solve1()
{
	int rt;
	for(int i=1;i<=n;i++)
		if(e[i].size()==n-1) rt=i;
	while(q--)
	{
		int s,t,ox,oy,r;
		s=read();
		t=read();
		ox=read();
		oy=read();
		r=read();
		int dis;
		if(s==t) dis=1;
		else if(s==rt||t==rt) dis=2;
		else dis=3;
		int x=dis,y=dis;
		if(!ox) x=1;
		if(!oy) y=1;
		int ans=x*y;
		if(r>=3)
		{
			print(ans);
			putchar('\n');
			continue;
		}
		if(s!=rt&&t!=rt)
		{
			ans--;
			if(ox&&oy) ans--;
		}
		if(r==2)
		{
			print(ans);
			putchar('\n');
			continue;
		}
		if((s==rt&&t!=rt)||(s!=rt&&t==rt))
		{
			ans--;
			if(ox&&oy) ans--;
		}
		if(s!=rt&&t!=rt)
		{
			if(ox) ans--;
			if(oy) ans--;
			if(ox&&oy) ans-=2;
		}
		print(ans);
		putchar('\n');
	}
}
void dfs(int u)
{
	for(auto it=e[u].begin();it!=e[u].end();it++)
	{
		int v=*it;
		if(v==f[u][0]) continue;
		f[v][0]=u;
		dep[v]=dep[u]+1;
		dfs(v);
	}
}
int lca(int x,int y)
{
	if(dep[x]>dep[y]) swap(x,y);
	for(int i=16;i>=0;i--)
		if(dep[f[y][i]]>=dep[x]) y=f[y][i];
	if(x==y) return x;
	for(int i=16;i>=0;i--)
		if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	return f[x][0];
}
int dis(int x,int y)
{
	return dep[x]+dep[y]-2*dep[lca(x,y)]+1;
}
void solve2()
{
	dep[1]=1;
	dfs(1);
	for(int i=1;i<=16;i++)
		for(int j=1;j<=n;j++) f[j][i]=f[f[j][i-1]][i-1];
	while(q--)
	{
		int s,t,ox,oy,r;
		s=read();
		t=read();
		ox=read();
		oy=read();
		r=read();
		if(ox&&oy)
		{
			print(dis(s,t));
			putchar('\n');
			continue;
		}
		if(ox||oy) puts("1");
		else if(s==t) puts("1");
		else puts("0");
	}
}
int main()
{
//	freopen("industry9.in","r",stdin);
//	freopen("cdo.out","w",stdout);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	C=read();
	n=read();
	for(int i=1;i<n;i++)
	{
		int u,v;
		u=read();
		v=read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	q=read();
	if(C<=1)
	{
		solve1();
		return 0;
	}
	solve2();
	return 0;
}