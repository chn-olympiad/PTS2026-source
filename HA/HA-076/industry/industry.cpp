#include <bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=2e5+10,K=22;
int c,n,idx[M],nxt[M],head[N],tot=0,m,q,s,t,opx,opy,r,depth[N],f[N][K];
__int128 sz[N],a[N];
void read(int &x)
{
	int cnt=0;
	char c=getchar();
	while (c<'0' || c>'9') c=getchar();
	while ('0'<=c && c<='9') cnt=(cnt<<1)+(cnt<<3)+c-'0',c=getchar();
	x=cnt; 
}
void add(int x,int y)
{
	idx[++tot]=y;
	nxt[tot]=head[x];
	head[x]=tot;
}
int get()
{
	for (int i=1;i<=n;i++)
	{
		if (nxt[head[i]]) return i;
	}
}
int lca(int x,int y)
{
	int cnt=1;
	if (depth[x]<depth[y]) swap(x,y);
	for (int i=20;i>=0;i--)
	{
		if (depth[f[x][i]]>=depth[y])
		{
			cnt+=(1<<i);
			x=f[x][i];
		}
	}
	if (x==y) return cnt;
	for (int i=20;i>=0;i--)
	{
		if (f[x][i]!=f[y][i])
		{
			cnt+=(1<<(i+1));
			x=f[x][i],y=f[y][i];
		}
	}
	return cnt+2;
}
void solve1()
{
	if (!q) q=get();
	int ans=0;
	if (opx+opy==0) ans=(s==t ? 1 : r>=(s==q ? 2 : 3));
	else if (opx+opy==1)
	{
		if (s==q && t==q) ans=1;
		else if (s==q || t==q) ans=1+(r>=2);
		else ans=1+(r>=2)+(r>=3);
	}
	else
	{
		if (s==q && t==q) ans=1;
		else if (s==q || t==q) ans=2+(r>=2)*2;
		else ans=3+(r>=2)*4+(r>=3)*2;
	}
	printf("%d\n",ans);
}
void solve2()
{
	int ans=0;
	if (opx+opy==0) ans=(s==t);
	else if (opx+opy==1) ans=1;
	else ans=lca(s,t);
	printf("%d\n",ans);
}
void solve3()
{
	int ans=0;
	if (s==t) ans=1;
	else
	{
		
	}
}
void dfs1(int now,int fa,int f)
{
	sz[now]=1;
	for (int i=head[now];i;i=nxt[i])
	{
		int y=idx[i];
		if (y==fa) continue;
		dfs1(y,now,f);
		if (!f) sz[now]+=sz[y]*10;
		else sz[now]+=sz[y]*2;
	}
	a[now]=sz[now];
}
void solve4()
{
	dfs1(s,0,0);
	sort(sz+1,sz+n+1),reverse(sz+1,sz+n+1);
	int ans=0;
	for (int i=1;i<=n;i++)
	{
		if (sz[i]==a[t])
		{
			ans=(i<=r);
			break;
		}
	}
	printf("%d\n",ans);
}
void solve5()
{
	dfs1(s,0,1);
	sort(sz+1,sz+n+1),reverse(sz+1,sz+n+1);
	int ans=0;
	for (int i=1;i<=n;i++)
	{
		if (sz[i]==a[t])
		{
			ans=(i<=r);
			break;
		}
	}
	printf("%d\n",ans);
}
void dfs(int now,int fa)
{
	depth[now]=depth[fa]+1,f[now][0]=fa;
	for (int i=1;i<=20;i++) f[now][i]=f[f[now][i-1]][i-1];
	for (int i=head[now];i;i=nxt[i])
	{
		int y=idx[i];
		if (y==fa) continue;
		dfs(y,now);
	}
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	read(c),read(n);
	for (int i=1;i<n;i++)
	{
		int x,y;
		read(x),read(y);
		add(x,y),add(y,x);
	}
	dfs(1,0);
	read(m);
	while (m--)
	{
		read(s),read(t),read(opx),read(opy),read(r);
		if (c==1) solve1();
		if (c==2) solve2();
		if (3<=c && c<=4) solve3();
		if (5<=c && c<=6) solve4();
		if (7<=c && c<=8) solve5();
	} 
	return 0;
}
