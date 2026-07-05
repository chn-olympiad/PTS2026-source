#include<cstdio>
#define ll long long
using namespace std;
const int N=5e3+3;
const ll Mod=998244353ll;
int C,T,n,h[N],cnt,f[N],tot[N],sn[N];
ll ln[N],gl,ans;
struct Edge
{
	int nxt,to,bz;
}e[N<<1];
ll ksm(ll x,ll y)
{
	ll res=1;
	while(y)
	{
		if(y&1) res=res*x%Mod;
		x=x*x%Mod;
		y>>=1;
	}
	return res;
}
void add(int u,int v)
{
	e[++cnt].to=v;
	e[cnt].nxt=h[u];
	e[cnt].bz=0;
	h[u]=cnt;
}
void fnd(int u,int fa)
{
	f[u]=fa;
	bool flg=0;
	for(int i=h[u];i;i=e[i].nxt)
	{
		int v=e[i].to;
		if(v==fa) continue;
		flg=1;
		fnd(v,u);
	}
	if(!flg) h[u]=0;
}
void chk(int u,int num)
{
	for(int i=h[u];i;i=e[i].nxt)
	{
		int v=e[i].to;
		if(v==f[u]) continue;
		chk(v,num+(e[i].bz==0));
	}
	if(!h[u])
	{
		ln[u]=1;
	}
	else
	{
		int sum=0;ll nw=0;
		for(int i=h[u];i;i=e[i].nxt)
		{
			int v=e[i].to;
			if(v==f[u]) continue;
			sum+=ln[v];
			if(e[i].bz) nw=ln[v]; 
		}
		ln[u]=nw+1;
		gl=(ll)gl*nw%Mod*ksm(sum,Mod-2)%Mod;
	}
	tot[u]=num;
}
void dfs(int u)
{
//	printf("    %d %d\n",u,h[u]);
	if(u>n)
	{
		gl=1ll;
		chk(1,0);
		for(int i=1;i<=n;i++)
		{
			ans=(ans+(ll)tot[i]*gl%Mod)%Mod;
//			printf("%d   %d   %d %lld  %lld\n",i,sn[i],tot[i],gl,ksm(6,Mod-2));
		}
//		printf("\n\n");
		return;
	}
	if(h[u]==0) dfs(u+1);
	else
	{
		for(int i=h[u];i;i=e[i].nxt)
		{
			int v=e[i].to;
			if(v==f[u]) continue;
			e[i].bz=e[i^1].bz=1;
			sn[u]=v;
			dfs(u+1);
			e[i].bz=e[i^1].bz=0;
		}
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--)
	{
		scanf("%d",&n);
		for(int i=1;i<=n;i++)
			h[i]=0;
		cnt=1;
		bool flg=0;
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			add(u,v);
			add(v,u);
			if(u!=i||v!=i+1) flg=1;
		}
		if(!flg)
		{
			printf("0\n");
			continue;
		}
		ans=0;
		fnd(1,0);
		dfs(1);
		printf("%lld\n",ans);
	}
	return 0;
}
