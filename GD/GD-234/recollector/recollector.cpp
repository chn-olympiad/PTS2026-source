# include <cstdio>
# include <cstring>
# include <algorithm>
# define int long long
# define mod 998244353
using namespace std;
const int G=3,Gi=332748118;
int Tid,T,n,ls[5007],nx[10007],e[10007];
int em,limit,r[20007],fz[5003],a[10003];
int f[5003][5003],g[5003][5003],sum,cnt,m=100;
int h[5003][5003],sz[5007],L,s[5007],b[10007];
int pow1(int x,int y)
{
	int ans=1;
	while(y)
	{
		if(y%2==1) ans=ans*x%mod;
		x=x*x%mod;
		y/=2;
	}
	return ans;
}
void input(int x,int y)
{
	em++;
	e[em]=y;
	nx[em]=ls[x];
	ls[x]=em;
}
void clear()
{
	memset(ls,0,sizeof(ls));
	memset(nx,0,sizeof(nx));
	memset(e,0,sizeof(e));
	memset(f,0,sizeof(f));
	memset(sz,0,sizeof(sz));
	em=0,sum=0;
}
void NTT(int *x,int y)
{
	for(int i=0;i<limit;i++)
	{
		if(i<r[i]) swap(x[i],x[r[i]]);
	}
	for(int i=1;i<limit;i*=2)
	{
		int Wn=pow1((y==1)?G:Gi,(mod-1)/(i*2));
		for(int j=0;j<limit;j+=i*2)
		for(int k=0,w=1;k<i;k++,w=w*Wn%mod)
		{
			int p=x[j+k],q=w*x[i+j+k]%mod;
			x[j+k]=(p+q)%mod,x[i+j+k]=(p-q+mod)%mod;
		}
	}
	if(y==-1)
	{
		int ans=pow1(limit,mod-2);
		for(int i=0;i<limit;i++) x[i]=x[i]*ans%mod;
	}
}
void dg(int x,int y)
{
	sz[x]=1;
	for(int i=ls[x];i;i=nx[i])
	{
		if(e[i]==y) continue;
		dg(e[i],x);
		sz[x]+=sz[e[i]];
	}
	if(sz[x]==1)
	{
		f[x][1]=1;
		return;
	}
	cnt=0;
	for(int i=ls[x];i;i=nx[i])
	{
		if(e[i]==y) continue;
		s[++cnt]=e[i];
	}
	for(int i=0;i<=cnt+1;i++)
	for(int j=0;j<=n;j++)
		g[i][j]=h[i][j]=0;
	g[0][0]=h[cnt+1][0]=1;
	int ans=0;
	for(int i=1;i<=cnt;i++)
	{
		for(int k=0;k<=ans;k++)
		for(int t=1;t<=sz[s[i]];t++)
			g[i][k+t]=(g[i][k+t]+g[i-1][k]*f[s[i]][t])%mod;
		ans+=sz[s[i]];
	}
	ans=0;
	for(int i=cnt;i>=1;i--)
	{
		for(int k=0;k<=ans;k++)
		for(int t=1;t<=sz[s[i]];t++)
			h[i][k+t]=(h[i][k+t]+h[i+1][k]*f[s[i]][t])%mod;
		ans+=sz[s[i]];
	}
	for(int i=1;i<=cnt;i++)
	{
		for(int j=0;j<limit;j++) a[j]=g[i-1][j];
		for(int j=0;j<limit;j++) b[j]=h[i+1][j];
		//for(int j=0;j<limit;j++) printf("%lld %lld\n",a[j],b[j]);
		//printf("\n");
		//printf("%lld ",b[0]);
		//printf("\n");
		NTT(a,1),NTT(b,1);
		//printf("%lld\n",a[0]);
		for(int j=0;j<limit;j++) a[j]=a[j]*b[j]%mod;
		NTT(a,-1);
 		for(int j=1;j<=sz[s[i]];j++)
		for(int k=0;k<=sz[x]-sz[s[i]]-1;k++)
		{
			//if(a[k]>0) printf("%lld %lld\n",k,a[k]);
			int ans=pow1(k+j,mod-2)*j%mod*f[s[i]][j]%mod*a[k]%mod;
			f[x][j+1]=(f[x][j+1]+ans)%mod;
			sum=(sum+(sz[x]-sz[s[i]]-1)*ans)%mod;
		}
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&Tid,&T);
	for(int happy=1;happy<=T;happy++)
	{
		clear();
		scanf("%lld",&n);
		m=n;
		limit=1,L=0;
		while(limit<=2*n) limit*=2,L++;
		for(int i=0;i<limit;i++) r[i]=(r[i/2]/2)|((i&1)<<(L-1));
		for(int i=1;i<n;i++)
		{
			int x,y;
			scanf("%lld%lld",&x,&y);
			input(x,y),input(y,x);
		}
		dg(1,0);
		printf("%lld\n",sum);
	}
	return 0;
}
