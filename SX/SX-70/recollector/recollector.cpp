#include<bits/stdc++.h>
using namespace std;
const long long maxn=5005,mod=998244353;
struct hash
{
	long long num;
	hash(long long x){this->num=x;}
	hash(){this->num=0;}
	hash operator+(hash x){return {(num+x.num)%mod};}
	hash operator+(long long x){return {(num+x)%mod};}
	hash operator*(hash x){return {(num*x.num)%mod};}
	hash operator*(long long x){return {(num*x)%mod};}
	hash pow(long long a,long long b)
	{
		hash c=a,d=1;
		while(b>0)
		{
			if(b&1)
				d=d*c;
			c=c*c;
			b/=2;
		}
		return d;
	}
	hash operator/(hash x){return (*this)*pow(x.num,mod-2);}
}l[maxn][maxn],pre[maxn][maxn],las[maxn][maxn],cnt[maxn][maxn],P[maxn][maxn],qing[maxn][maxn],sig[maxn],ans;
long long n,fa[maxn],son[maxn][maxn],ss[maxn],e[maxn][maxn],es[maxn];
void dfs1(long long p)
{
	bool flag=1;
	for(long long i=0;i<es[p];i++)
		if(e[p][i]!=fa[p])
		{
			fa[e[p][i]]=p,son[p][++ss[p]]=e[p][i];
			dfs1(e[p][i]);
			flag=0;
		}
	pre[0][0]=las[0][0]=1;
	for(long long i=1;i<=ss[p];i++)
		for(long long j=0;j<n;j++)
			for(long long k=1;k<n;k++)
				pre[son[p][i]][j+k]=pre[son[p][i]][j+k]+pre[son[p][i-1]][j]*l[son[p][i]][k]*k;
	for(long long i=ss[p];i>0;i--)
		for(long long j=0;j<n;j++)
			for(long long k=1;k<n;k++)
				las[son[p][i]][j+k]=las[son[p][i]][j+k]+las[son[p][i+1]][j]*l[son[p][i]][k]*k;
	for(long long i=1;i<=ss[p];i++)
	{
		for(long long j=0;j<n;j++)
			for(long long k=0;k<n;k++)
				cnt[son[p][i]][j+k]=cnt[son[p][i]][j+k]+pre[son[p][i-1]][j]*las[son[p][i+1]][k];
		for(long long j=0;j<n;j++)
			for(long long k=1;k<n;k++)
				if(cnt[son[p][i]][k].num!=0)
					P[son[p][i]][j]=P[son[p][i]][j]+l[son[p][i]][j]*j/(cnt[son[p][i]][k]+l[son[p][i]][j]*j);
		if(ss[p]==1)
			P[son[p][i]][1]=1;
		for(long long j=1;j<n;j++)
			l[p][j+1]=l[p][j+1]+P[son[p][i]][j];
		for(long long j=1;j<n;j++)
			P[son[p][i]][0]=P[son[p][i]][0]+P[son[p][i]][j];
	}
	if(flag)
	{
		l[p][1]=1;
	}
}
void dfs2(long long p)
{
	if(fa[p]==0)
		qing[p][0]=1;
	else
		for(long long i=0;i<n;i++)
		{
			qing[p][i]=qing[p][i]+qing[fa[p]][i]*P[p][0];
			qing[p][i+1]=qing[p][i+1]+qing[fa[p]][i]*((mod+1-P[p][0].num)%mod);
		}
	for(long long i=1;i<n;i++)
		sig[p]=sig[p]+qing[p][i]*i;
	for(long long i=1;i<=ss[p];i++)
		dfs2(son[p][i]);
}
void solve()
{
	scanf("%lld",&n);
	for(long long i=1,u,v;i<n;i++)
	{
		scanf("%lld%lld",&u,&v);
		e[u][es[u]++]=v,e[v][es[v]++]=u;
	}
	dfs1(1);
	dfs2(1);
	for(long long i=1;i<=n;i++)
		ans=ans+sig[i];
	printf("%lld\n",ans.num);
	/*for(int i=1;i<=n;i++)
		printf("sig[%d]:%lld\n",i,sig[i].num);
	for(int i=0;i<n;i++)
		printf("l[8][%d]:%lld\n",i,l[8][i].num);
	for(int i=0;i<n;i++)
		printf("P[8][%d]:%lld\n",i,P[8][i].num);*/
}
int main()
{
	int T=1;
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d",&T);
	scanf("%d",&T);
	while(T--)
		solve();
}