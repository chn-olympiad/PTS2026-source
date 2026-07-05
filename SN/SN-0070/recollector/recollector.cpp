#include <bits/stdc++.h>
#define LL long long
#define mod 998244353LL
#define maxn 5005
using namespace std;

int add (int x,int y) { x+=y; return x<mod?x:x-mod; } void ADD (int &x,int y) { x=add(x,y); }
int sub (int x,int y) { x-=y; return x>= 0?x:x+mod; } void SUB (int &x,int y) { x=sub(x,y); }
int mul (int x,int y) { return (1LL*x*y)%mod; }       void MUL (int &x,int y) { x=mul(x,y); }
int pw (int x,int m=mod-2)  { int t=1; for (;m;m>>=1,MUL(x,x)) if (m&1) MUL(t,x); return t; }
int chu (int x,int y) { return (1LL*x*pw(y))%mod; }   void CHU (int &x,int y) { x=chu(x,y); }

int n; vector <int> E[maxn];
int siz[maxn],len[maxn];
int f[maxn][maxn],g[maxn],ct;
int l[maxn],r[maxn][maxn],sz[maxn];
void addEdge ()
{
	int u,v; cin>>u>>v;
	E[u].push_back(v),E[v].push_back(u);
}
void dfs (int u,int fa)
{
	siz[u]=len[u]=0; int flag=0;
	for (int v:E[u]) if (v!=fa) flag=1,dfs(v,u);
	int tt=0; r[0][0]=1; for (int o=(int)E[u].size()-1;o>=0;o--)
	{
		int v=E[u][o]; if (v==fa) continue;
		for (int i=0;i<=siz[u]+len[v];i++) r[tt+1][i]=0;
		for (int i=0;i<=siz[u];i++) for (int j=1;j<=len[v];j++)
			ADD(r[tt+1][i+j],mul(r[tt][i],f[v][j]));
		siz[u]+=len[v],sz[++tt]=siz[u];
	}
	l[0]=1; for (int i=1;i<=n;i++) l[i]=0;
	siz[u]=0; for (int v:E[u]) if (v!=fa)
	{
		--tt; for (int i=0;i<=siz[u];i++) for (int j=0;j<=sz[tt];j++)
			ADD(g[i+j],mul(l[i],r[tt][j]));
		for (int i=1;i<=len[v];i++) for (int j=0;j<=siz[u]+sz[tt];j++)
		{
			int tt=mul(mul(f[v][i],g[j]),chu(i,i+j));
			ADD(f[u][i+1],tt),SUB(ct,mul(tt,siz[v]));
		}
		for (int i=0;i<=siz[u]+sz[tt];i++) g[i]=0;
		for (int i=0;i<=siz[u];i++) for (int j=1;j<=len[v];j++)
			ADD(g[i+j],mul(l[i],f[v][j]));
		siz[u]+=len[v],len[u]=max(len[u],len[v]);
		for (int i=0;i<=siz[u];i++) l[i]=g[i],g[i]=0;
	}
	len[u]++,siz[u]++; if (fa) ADD(ct,siz[u]);
	if (!flag) { f[u][1]=1; return ; }
}
void mian ()
{
	cin>>n; for (int i=1;i<=n;i++) E[i].clear(); ct=0;
	for (int i=1;i<=n;i++) for (int j=0;j<=n;j++) f[i][j]=0;
	for (int i=1;i<n;i++) addEdge(); dfs(1,0); cout<<ct<<'\n';
}
int main ()
{
	freopen ("recollector.in","r",stdin);
	freopen ("recollector.out","w",stdout);
	int T; cin>>T>>T; while (T--) mian(); return 0;
}
