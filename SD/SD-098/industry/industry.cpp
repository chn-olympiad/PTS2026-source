//when you use vector or deque.jpg
//by OldDriverTree
#include<bits/stdc++.h>
#define range(vec) vec.begin(),vec.end()
#define P pair<int,int>
#define int long long
#define mid (l+r>>1)
using namespace std;
const int N=1e5+1;
vector<int> g[N];
int c,n,m;

int read() {
	int x=0; bool f=true; char c=0;
	while (!isdigit(c) ) f&=(c!='-'),c=getchar();
	while (isdigit(c) ) x=x*10+(c&15),c=getchar();
	return f?x:-x;
}
namespace Subtask1
{
	int rt,deg[N];
	int f(int x,int y) {
		if (x==rt) return y==rt?1:2;
		else return x==y?1:y==rt?2:3;
	}
	void main()
	{
		n=read();
		for (int i=1;i<n;i++)
		deg[read()]++,deg[read()]++;
		rt=1; while (deg[rt]<n-1) rt++;
		m=read();
		while (m--) {
			int x=read(),y=read(),p=read(),q=read(),z=read(),cnt=0;
			vector<int> path;
			if (x==y) path={x};
			else if (x==rt||y==rt) path={x,y};
			else path={x,y,rt};
			if (!p&&!q) cnt=(f(x,y)<=z);
			else if (!p&&q) for (int o:path) cnt+=(f(x,o)<=z);
			else if (p&&!q) for (int o:path) cnt+=(f(o,y)<=z);
			else for (int a:path) for (int b:path) cnt+=(f(a,b)<=z); 
			printf("%lld\n",cnt);
		}
	}
}
namespace Subtask2
{
	vector<int> g[N];
	int dep[N],fa[N][17];
	void dfs(int u) {
		dep[u]=dep[fa[u][0] ]+1;
		for (int i=1;(1<<i)<=n;i++) fa[u][i]=fa[fa[u][i-1] ][i-1];
		for (int v:g[u]) if (v^fa[u][0]) fa[v][0]=u,dfs(v); 
	}
	int LCA(int x,int y)
	{
		if (dep[x]>dep[y]) swap(x,y);
		for (int i=__lg(n);~i;i--)
			if (dep[x]<=dep[fa[y][i] ])
				y=fa[y][i];
		if (x==y) return x;
		for (int i=__lg(n);~i;i--)
			if (fa[x][i]!=fa[y][i])
				x=fa[x][i],y=fa[y][i];
		return fa[x][0];
	}
	void main()
	{
		n=read();
		for (int i=1;i<n;i++) {
			int x=read(),y=read();
			g[x].push_back(y),g[y].push_back(x);
		}
		dfs(1),m=read();
		while (m--) {
			int x=read(),y=read(),p=read(),q=read(); read();
			if (p&&q) printf("%lld\n",dep[x]+dep[y]-2*dep[LCA(x,y)]+1);
			else if (p||q||x==y) puts("1"); else puts("0");
		}
	}
}
namespace Subtask3
{
	int root,bel[N],rk[N];
	vector<int> pos,p[N];
	struct node {
		int ls,rs,siz; 
	}T[N];
	
	int calc(int x,int y) {
		for (int i=0;i<min(p[x].size(),p[y].size() );i++)
		if (rk[bel[p[x][i] ] ]<rk[bel[p[y][i] ] ]) return -1;
		else if (rk[bel[p[x][i] ] ]>rk[bel[p[y][i] ] ]) return 1;
		if (p[x].size()>p[y].size() ) return -1;
		else return p[x].size()<p[y].size();
	}
	void work(int rt) {
		if (!rt) return;
		work(T[rt].ls);
		pos.push_back(rt);
		work(T[rt].rs);
	}
	int rebuild(int l,int r,int s,int t) {
		if (l>r) return 0;
		int rt=pos[mid]; rk[rt]=(s+t)>>1;
		T[rt].ls=rebuild(l,mid-1,s,rk[rt]-1);
		T[rt].rs=rebuild(mid+1,r,rk[rt]+1,t);
		T[rt].siz=r-l+1; return rt;
	}
	void Insert(int &rt,int x,int s,int t)
	{
		if (!rt) {
			rk[rt=x]=(s+t)>>1;
			T[rt]={0,0,1},bel[rt]=rt;
			return;
		}
		int val=calc(x,rt);
		if (!val) return bel[x]=rt,void();
		else if (val<0) Insert(T[rt].ls,x,s,rk[rt]-1);
		else Insert(T[rt].rs,x,rk[rt]+1,t);
		int p=T[T[rt].ls].siz,q=T[T[rt].rs].siz;
		if (p>q) swap(p,q); T[rt].siz=p+q+1; if (p*4+1<q)
		work(rt),rt=rebuild(0,pos.size()-1,s,t),pos.clear();
	}
	void dfs(int u,int fa)
	{
		p[u].clear();
		for (int v:g[u]) if (v^fa)
		{
			dfs(v,u); vector<int> t;
			p[v].insert(p[v].begin(),v);
			int i=0,j=0;
			while (i<p[u].size()&&j<p[v].size() ) {
				if (rk[bel[p[u][i] ] ]<rk[bel[p[v][j] ] ]) t.push_back(p[u][i++]);
				else t.push_back(p[v][j++]);
			}
			while (i<p[u].size() ) t.push_back(p[u][i++]);
			while (j<p[v].size() ) t.push_back(p[v][j++]); 
			p[v].erase(p[v].begin() ),p[u].swap(t);
		}
		Insert(root,u,0,1e18);
	}
	void main()
	{
		n=read();
		for (int i=1;i<n;i++) {
			int x=read(),y=read();
			g[x].push_back(y),g[y].push_back(x);
		}
		m=read();
		while (m--) {
			int x=read(),y=read(),p=read(),q=read(),z=read(); root=0,dfs(x,0);
			for (int i=1;i<=n;i++) if (rk[bel[i] ]<rk[bel[y] ]) z--; puts(z>0?"1":"0");
		}
	}
}
main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read(); if (c==1) Subtask1::main();
	else if (c==2) Subtask2::main();
	else Subtask3::main(); return 0;
}
/*
大胆猜测若 A 包含 B，则 A>B 
所以 f(x,y)=1 当且仅当 x=y 
建议竞选徐气温最不是题奖 
12:27 写完了 24pts 
13:06 过了大样例，industry12 跑了 2.5s 
*/
