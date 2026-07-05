#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<algorithm>
#define N 5005
#define int long long
#define ll long long
#define ul unsigned long long
#define db double
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define rf(i,r,l) for(int i=r;i>=l;i--)
#define sym() system("pause")
#define mem(x) memset(x,0,sizeof(x))
using namespace std;
int C,T,n,m,k,h[N],cnt,son[N],fa[N],sz[N],inv[N],ans,op,x,y,z;
int f[N][N],g[N][N],ff[N];
const int mod=998244353;
struct edge{int v,n;}e[N<<1];
void ad(int u,int v){e[++cnt]={v,h[u]};h[u]=cnt;}
void swap(int &x,int &y){int t=x;x=y;y=t;}
int max(int x,int y){return x>y?x:y;}
int min(int x,int y){return x<y?x:y;}
void dfs1(int u,int f)
{
	fa[u]=f;sz[u]=1;
	for(int i=h[u];i;i=e[i].n)
	{
		int v=e[i].v;
		if(v!=f)dfs1(v,u),sz[u]+=sz[v];
	}
}
void dfs(int u)
{
	ff[u]=1;
	if(!son[u])return;
	int sum=0;
	for(int i=h[u];i;i=e[i].n)
	{
		int v=e[i].v;
		if(v==fa[u])continue;
		dfs(v);
		if(v!=son[u])y+=sz[v];
		sum+=ff[v];
	}
	ff[u]=ff[son[u]]+1;
	x=x*ff[son[u]]%mod*inv[sum]%mod;
}
void dfs2(int u)
{
	if(u==n+1)
	{
		x=1;y=0;
		dfs(1);
		ans=(ans+x*y)%mod;
		return;
	}
	son[u]=0;
	for(int i=h[u];i;i=e[i].n)
	{
		int v=e[i].v;
		if(v!=fa[u])son[u]=v,dfs2(u+1);
	}
	if(!son[u])dfs2(u+1);
}
int fp(int a,int n)
{
	int ans=1;
	while(n)
	{
		if(n&1)ans=ans*a%mod;
		a=a*a%mod;
		n>>=1;
	}
	return ans;
}
int ny(int x){return fp(x,mod-2);}
int read(){
	int sum=0;bool f=0;char c=getchar();
	for(;c<48||c>57;c=getchar())if(c==45)f=1;
	for(;c>=48&&c<=57;c=getchar())sum=sum*10+(c&15);
	return f?-sum:sum;
}
signed main(){
	freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
	inv[1]=1;fo(i,2,N-1)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	C=read();T=read();
	while(T--)
	{
		n=read();ans=0;
		fo(i,1,n-1)x=read(),y=read(),ad(x,y),ad(y,x);
		dfs1(1,0);
		if(C<=5)
		{
			dfs2(1);
			printf("%lld\n",ans);
		}
		else if(C<=7)printf("%lld\n",0);
		cnt=0;fo(i,1,n)h[i]=0;
	}
	return 0;
}
