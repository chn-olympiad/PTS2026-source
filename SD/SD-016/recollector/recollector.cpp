#include<iostream>
#include<algorithm>
#include<cstring>
#include<cstdio>
#define LL long long
#define pb push_back
#define mms(x) memset(x,0,sizeof(x));
const int mod=998244353;
const int maxn=5005;
using namespace std;
int read()
{
	int l=0,k=1;
	char ch=getchar();
	while (ch<'0'||ch>'9')
	{
		if (ch=='-') k=-1;
		ch=getchar();
	}
	while (ch>='0'&&ch<='9')
	{
		l=l*10+ch-'0';
		ch=getchar();
	}
	return l*k;
}
void write(int x)
{
	if (x>9) write(x/10);
	putchar(x%10+'0');
}
LL qm(LL x,int p=mod-2)
{
	LL ans=1;
	while (p)
	{
		if (p&1) ans=ans*x%mod;
		x=x*x%mod;p>>=1;
	}
	return ans;
}
int n;
vector<int>v[maxn];
int fa[maxn],d[maxn],D[maxn],siz[maxn],now[maxn];
LL ans;
LL f[maxn],g[maxn],G[maxn][maxn],rev[maxn];
void pls(LL &x,LL y) {x=(x+y)%mod;}
void dfs(int x)
{
	siz[x]=1;
	for (int y:v[x]) if (y!=fa[x])
	{
		fa[y]=x;dfs(y);
		siz[x]+=siz[y];
		d[x]=max(d[x],d[y]+1);
		D[x]=min(D[x],D[y]+1);
	}
	
	int ed=0,s=0;
	for (int y:v[x]) if (y!=fa[x]) now[++ed]=y;
	if (!ed) {G[x][0]=1;D[x]=d[x]=1;return;}
	
	mms(f);f[0]=1;int low=0;
	for (int i=1;i<=ed;i++)
	{
		int y=now[i];mms(g);
		for (int k=0;k<=s;k++)
			for (int j=0;j<=d[y]-D[y];j++)
				pls(g[k+j],f[k]*G[y][j]%mod);
		s+=d[y]-D[y];swap(g,f);low+=D[y];
	}
	
	for (int i=1;i<=ed;i++)
	{
		int y=now[i];mms(g);
		int dn=d[y]-D[y];
		for (int j=0;j<=s-dn;j++)
		{
			g[j]=f[j];
			for (int k=0;k<j;k++) pls(g[j],mod-g[k]*G[y][j-k]%mod);
			g[j]=g[j]*qm(G[y][0])%mod;
		}
		for (int j=0;j<=dn;j++)
			for (int k=0;k<=s-dn;k++)
			{
				LL v=g[k]*rev[low+k+j]%mod*G[y][j]%mod;
				pls(G[x][D[y]+j+1-D[x]],v*(j+D[y])%mod),pls(ans,v*(k+low-D[y])%mod*siz[y]);
			}
	}
}
void clr()
{
	ans=0;
	for (int i=1;i<=n;i++) v[i].clear();
	mms(G);mms(f);mms(g);
	memset(d,0,sizeof(d));
	memset(fa,0,sizeof(fa));
	memset(D,0x3f,sizeof(D));
}
void mian()
{
	clr();
	n=read();
	for (int i=1;i<=n;i++) rev[i]=qm(i);
	for (int i=1;i<n;i++)
	{
		int x=read();int y=read();
		v[x].pb(y);v[y].pb(x);
	}
	dfs(1);
	write(ans);putchar('\n');
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;c=read();T=read();
	while (T--) mian();
	return 0;
}
/*
0 1
19
7 10
14 3
17 9
13 7
13 15
2 1
14 6
11 5
17 7
7 16
12 3
18 13
2 8
18 8
15 14
7 4
1 19
5 9



549034400
ÒÑÑÏËà¿¨ËÀ

*/
