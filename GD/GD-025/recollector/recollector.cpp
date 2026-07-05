#include<cstdio>
using namespace std;
const long long mod=998244353;
long long T,I,i,n,f[5050][5050],u[5050],v[5050],mp[5050][5050],fa[5050],deep[5050],siz[5050],rr[5050],ny[5050],ss[5050],tt[5050],zz[5050],ans;
long long power(long long a,long long b)
{
	long long k=a,ans=1;
	while(b)
	{
		if(b&1)
		ans=ans*k%mod;
		k=k*k%mod;
		b=b>>1;
	}
	return ans;
}
void dfs(long long x)
{
	long long i;
	siz[x]=1;
	deep[x]=deep[fa[x]]+1;
	for(i=1;i<=mp[x][0];i++)
	if(mp[x][i]!=fa[x])
	{
		fa[mp[x][i]]=x;
		dfs(mp[x][i]);
		siz[x]=siz[x]+siz[mp[x][i]];
	}
}
void getans(long long x)
{
	long long i,j,k,t,cnt;
	for(i=1;i<=siz[x];i++)
	f[x][i]=0;
	if(siz[x]==1)
	{
		f[x][1]=1;
		rr[x]=1;
		return;
	}
	for(i=1;i<=mp[x][0];i++)
	if(mp[x][i]!=fa[x])
	getans(mp[x][i]);
	ss[0]=1;
	cnt=0;
	for(i=1;i<=mp[x][0];i++)
	if(mp[x][i]!=fa[x])
	{
		for(j=0;j<=cnt+rr[mp[x][i]];j++)
		tt[j]=0;
		for(j=0;j<=cnt;j++)
		for(k=1;k<=rr[mp[x][i]];k++)
		tt[j+k]=(tt[j+k]+ss[j]*f[mp[x][i]][k])%mod;
		for(j=0;j<=cnt+rr[mp[x][i]];j++)
		ss[j]=tt[j];
		cnt=cnt+rr[mp[x][i]];
	}
	for(i=1;i<=cnt;i++)
	zz[i]=ss[i];
	for(i=1;i<=mp[x][0];i++)
	if(mp[x][i]!=fa[x])
	{
		for(j=0;j<=cnt-rr[mp[x][i]];j++)
		tt[j]=0;
		t=power(f[mp[x][i]][rr[mp[x][i]]],mod-2);
		for(j=cnt-rr[mp[x][i]];j>=0;j--)
		{
			tt[j]=ss[j+rr[mp[x][i]]]*t%mod;
			for(k=1;k<=rr[mp[x][i]];k++)
			ss[j+k]=(ss[j+k]-tt[j]*f[mp[x][i]][k]%mod+mod)%mod;
		}
		for(j=0;j<=cnt-rr[mp[x][i]];j++)
		for(k=1;k<=rr[mp[x][i]];k++)
		{
			ans=(ans-siz[mp[x][i]]*k*ny[j+k]%mod*tt[j]%mod*f[mp[x][i]][k]%mod+mod)%mod;
			f[x][k+1]=(f[x][k+1]+k*ny[j+k]%mod*tt[j]%mod*f[mp[x][i]][k])%mod;
		}
		for(j=0;j<=cnt;j++)
		ss[j]=zz[j];
	}
	rr[x]=siz[x];
	while(f[x][rr[x]]==0)
	rr[x]--;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%*d%lld",&T);
	for(I=1;I<=T;I++)
	{
		scanf("%lld",&n);
		for(i=1;i<n;i++)
		{
			scanf("%lld%lld",&u[i],&v[i]);
			mp[u[i]][0]++;
			mp[u[i]][mp[u[i]][0]]=v[i];
			mp[v[i]][0]++;
			mp[v[i]][mp[v[i]][0]]=u[i];
		}
		for(i=1;i<=n;i++)
		ny[i]=power(i,mod-2);
		dfs(1);
		ans=0;
		for(i=1;i<=n;i++)
		ans=ans+deep[i]-1;
		getans(1);
		printf("%lld\n",ans);
		for(i=1;i<=n;i++)
		{
			mp[i][0]=0;
		}
	}
}
