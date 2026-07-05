#include<bits/stdc++.h>
#define fo(i,l,r) for(int i=(l);i<=(r);++i)
#define fd(i,l,r) for(int i=(l);i>=(r);--i)
#define fu(i,l,r) for(int i=(l);i<(r);++i)
#define pi pair<int,int>
#define eb emplace_back
#define vi vector<int>
#define fi first
#define se second
#define ll long long
using namespace std;
const int N=5007,mo=998244353;
int n,sz[N];
ll f[N][N],g[N],p[N],q[N],ans;
ll iv[N];
vi e[N];
ll ksm(ll x,int y){ll s=1;for(;y;y>>=1,x=x*x%mo)if(y&1)s=s*x%mo;return s;}
void init(int n)
{
	iv[1]=1;fo(i,2,n) iv[i]=(mo-mo/i)*iv[mo%i]%mo;
}
void calc(int n,int m)
{
//	fo(i,0,n) printf("%lld ",p[i]); printf("\n");
//	fo(i,0,m) printf("%lld ",q[i]); printf("\n");
	ll iv=ksm(q[0],mo-2);
	fo(i,0,n)
	{
		ll w=0;
		fo(j,1,min(i,m)) w=(w+q[j]*p[i-j])%mo;
		p[i]=(p[i]+mo-w)*iv%mo;
	}
}
void dfs(int x,int y)
{
	sz[x]=1;
	fo(i,0,n) f[x][i]=0;
	f[x][0]=1;
	for(int i:e[x]) if(i!=y)
	{
		dfs(i,x);
		fo(u,0,sz[x]) fo(v,0,sz[i]) if(f[x][u]&&f[i][v])
		{
			g[u+v]=(g[u+v]+f[x][u]*f[i][v])%mo;
		}
		sz[x]+=sz[i];
		fo(u,0,sz[x]) f[x][u]=g[u],g[u]=0;
	}
	if(x!=1) ans=(ans+sz[x])%mo;
	if(sz[x]==1)
	{
		f[x][0]=0;f[x][1]=1;return;
	}
	for(int i:e[x]) if(i!=y)
	{
		int o=0;
		while(o<=sz[i]&&!f[i][o]) o++;
		fo(u,o,sz[x]-sz[i]+o) p[u-o]=f[x][u];
		fo(u,o,sz[i]) q[u-o]=f[i][u];
		calc(sz[x]-sz[i],sz[i]-o);
		fo(u,0,sz[x]-sz[i]) fo(v,0,sz[i]) if(p[u]&&f[i][v])
		{
			ll s=p[u]*f[i][v]%mo*v%mo*iv[u+v]%mo;
			g[v+1]=(g[v+1]+s)%mo;
			ans=(ans+(mo-s)*sz[i])%mo;
		}
	}
	fo(u,0,sz[x]) f[x][u]=g[u],g[u]=0;
}
void work()
{
	ans=0;
	scanf("%d",&n);
	fo(i,1,n) e[i].clear();
	fu(i,1,n)
	{
		int x,y;scanf("%d%d",&x,&y);
		e[x].eb(y);e[y].eb(x);
	}
	dfs(1,0);
	printf("%lld\n",ans);
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init(N-1);
	int T;scanf("%*d%d",&T);
	while(T--) work();
}
