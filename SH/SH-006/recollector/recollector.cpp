#include<bits/stdc++.h>
using namespace std;
#define int long long
namespace IO
{
	char buf[1<<15],*p1,*p2,ibuf;
	#define getchar() (p1==p2&&(p2=(p1=buf)+fread(buf,1,sizeof(buf),stdin)),p1==p2?EOF:*p1++)
	int rd(int x=0,int f=1)
	{
		for(;!isdigit(ibuf);ibuf=getchar())if(ibuf=='-')f=-1;
		for(;isdigit(ibuf);ibuf=getchar())x=x*10+(ibuf^48);
			return x*f;
	}
}
using IO::rd;
const int mod=998244353;
vector<int>v[5050];
int f[5050][5050];
int g[5050];
int tmp[5050];
int ans;
int siz[5050];
int inv[5050];
int qpow(int a,int b)
{
	int res=1;
	for(;b;b>>=1,a=a*a%mod)if(b&1)res=res*a%mod;
	return res;
}
void dfs(int x,int p=0)
{
	siz[x]=1;f[x][0]=1;
	for(int y:v[x])if(y^p)
	{
		dfs(y,x);
		int sx=siz[x],sy=siz[y];
		int sz=siz[x]+siz[y];
		for(int i=0;i<sz;i++)tmp[i]=0;
		for(int i=0;i<sx;i++)for(int j=0;j<sy;j++)tmp[i+j+1]+=f[x][i]*f[y][j]%mod;
		for(int i=0;i<sz;i++)f[x][i]=tmp[i]%mod;
		siz[x]+=siz[y];
	}
	for(int i=0;i<siz[x];i++)g[i]=f[x][i],f[x][i]=0;
	// cerr<<"G: "<<x<<endl;
	// for(int i=0;i<siz[x];i++)cerr<<g[i]<<' ';cerr<<endl;
	if(siz[x]==1)f[x][0]=1;
	for(int y:v[x])if(y^p)
	{
		// g div f[y]
		int sx=siz[x]-siz[y];
		int sy=siz[y];
		int sz=siz[x];
		int p=0;
		while(f[y][p]==0)p++;//never div 998244353
		int div=qpow(f[y][p],mod-2);
		for(int i=p;i<sz;i++)tmp[i]=g[i];
		// cerr<<endl;
		// cerr<<"CALC: "<<x<<' '<<y<<' '<<div<<endl;
		for(int i=0;i<sx;i++)
		{
			int gi=tmp[i+p+1]*div%mod;
			// cerr<<"GI: "<<gi<<endl;
			for(int j=p;j<sy;j++)
			{
				int res=inv[i+j+1]*(j+1)%mod*f[y][j]%mod*gi%mod;
				f[x][j+1]+=res;
				ans+=res*siz[y]%mod;
				// cerr<<"ANS: "<<i<<' '<<j<<' '<<ans%mod<<' '<<f[y][j]<<' '<<gi<<endl;
			}
			for(int j=p;j<sy;j++)(tmp[i+j+1]-=gi*f[y][j])%=mod;//may be minus
		}
		// cerr<<endl;
	}
	for(int i=0;i<siz[x];i++)f[x][i]%=mod;
	// cerr<<"F: "<<x<<endl;
	// for(int i=0;i<siz[x];i++)cerr<<f[x][i]<<' ';cerr<<endl;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1]=1;
	for(int i=2;i<=5005;i++)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	int c=rd(),T=rd();
	while(T--)
	{
		// cerr<<"CASESTART"<<endl;
		int n=rd();
		for(int i=1;i<=n;i++)v[i].clear();
		for(int i=1;i<n;i++)
		{
			int q=rd(),w=rd();
			v[q].push_back(w);
			v[w].push_back(q);
		}
		ans=0;
		dfs(1);
		ans=(mod-ans%mod)%mod;
		for(int i=2;i<=n;i++)ans+=siz[i];
		printf("%lld\n",ans%mod);
	}
}