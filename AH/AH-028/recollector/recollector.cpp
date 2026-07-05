#include<bits/stdc++.h>
using namespace std;
int read()
{
	int s=0,f=1;
	char ch=getchar();
	while(!isdigit(ch))
	{
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)) s=s*10+ch-'0',ch=getchar();
	return s*f;
}
void write(int x)
{
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0');
}
const long long mod=998244353;
vector<int> g[5005];
int fa[5005];
long long p[5005],l[5005],ans[5005];
void exgcd(int a,int b,long long &x,long long &y)
{
	if(b==0){x=1,y=0;return ;}
	exgcd(b,a%b,y,x);
	y-=a/b*x;
}
long long r(long long a)
{
	if(a==1) return 1;
	long long x,y;
	exgcd(a,mod,x,y);
	return (x%mod+mod)%mod;
}
void dfs1(int u)
{
	for(int i=0;i<(int)g[u].size();i++)
	{
		if(g[u][i]==fa[u]) continue;
		fa[g[u][i]]=u;
		dfs1(g[u][i]);
	}
}
void dfs2(int u)
{
	for(int i=0;i<(int)g[u].size();i++)
		if(g[u][i]!=fa[u]) dfs2(g[u][i]);
	long long s=0;
	for(int i=0;i<(int)g[u].size();i++)
		if(g[u][i]!=fa[u]) s=(s+l[g[u][i]])%mod;
	s=r(s);
	for(int i=0;i<(int)g[u].size();i++)
	{
		if(g[u][i]==fa[u]) continue;
		p[g[u][i]]=l[g[u][i]]*s%mod;
		l[u]=(l[u]+p[g[u][i]]*l[g[u][i]]%mod)%mod;
	}
	l[u]=(l[u]+1)%mod;
}
void dfs3(int u)
{
	if(u!=1) ans[u]=(p[u]+ans[fa[u]])%mod;
	for(int i=0;i<(int)g[u].size();i++)
		if(g[u][i]!=fa[u]) dfs3(g[u][i]);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	read();
	int t=read();
	while(t--)
	{
		int n=read();
		for(int i=1;i<=n;i++) g[i].clear(),fa[i]=p[i]=l[i]=ans[i]=0;
		for(int i=1;i<n;i++)
		{
			int u=read(),v=read();
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs1(1);
		dfs2(1);
		for(int i=1;i<=n;i++)
			p[i]=(1-p[i]+mod)%mod;
		dfs3(1);
		long long sum=0;
		for(int i=1;i<=n;i++)
			sum=(sum+ans[i])%mod;
		write(sum);
		putchar('\n');
	}
	return 0;
}
