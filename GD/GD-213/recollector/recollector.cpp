#include<bits/stdc++.h>
#define ll long long 
#define endl putchar('\n')
#define ygkg putchar(' ')
const ll mod=998244353;
const ll inf=1e16;
namespace io
{
	template<typename L>
	void in(L &x)
	{
		x=0;bool p=0;char ch=getchar();
		while(!isdigit(ch)) p=ch=='-',ch=getchar();
		do{x=(x<<3)+(x<<1)+(ch^48),ch=getchar();}while(isdigit(ch));
		if(p) x=-x;
	}
	template<typename L>
	void _out(L x){if(x) _out(x/10),putchar((x%10)^48);}
	template<typename L>
	void out(L x){_out(x>0?x:(x?(putchar('-'),-x):(putchar('0'),0))),ygkg;}
}
using namespace io;
using namespace std;
ll ksm(ll x,ll y,ll p)
{
	ll sum=1;
	for(;y;y>>=1)
	{
		if(y&1) sum=sum*x%mod;
		x=x*x%mod;
	}
	return sum;
}
ll inv[10015];
ll hd[5015],le;
struct Edge{ll to,nx;}e[10015];
void lj(ll u,ll v){e[++le]={v,hd[u]},hd[u]=le;}
void slj(ll u,ll v){lj(u,v),lj(v,u);}
ll siz[5015],sz[5015],ans[5015][5015],p[5015][5015],f[5015][5015],tem[5015],sum;
void clear(ll n)
{
	memset(hd,0,sizeof(ll)*(n+2));
	le=0;
}
void dfsp(ll u,ll fa)
{
	sz[u]=1;
	for(ll E=hd[u];E;E=e[E].nx)
	{
		ll v=e[E].to;
		if(v==fa) continue;
		dfsp(v,u);
		sz[u]+=sz[v];
	}
}
void dfs(ll u,ll fa)
{
	siz[u]=1;
	p[u][0]=1;
	if(sz[u]==1)
	{
		f[u][1]=1;
		return;
	}
	ll sums=0;
	for(ll E=hd[u];E;E=e[E].nx)
	{
		ll v=e[E].to;
		if(v==fa) continue;
		dfs(v,u);
		++sums;
//		for(ll i=1;i<=siz[u];++i)
//			for(ll j=1;j<=siz[v];++j)
//			{
//				p[u][i+j]+=p[u][i]*f[v][j];
//				ans[u][i+j]+=p[u][i]*f[v][j]*j*(sz[u]-sz[v]-1)+ans[u][i];
//			}
		ll dif=sz[u]-sz[v]-1;
		for(ll i=siz[u]+siz[v]-1;i>=1;--i)
		{
			p[u][i]=ans[u][i]=0;
			for(ll j=max(1ll,i-siz[u]+1);j<=min(siz[v],i);++j)
			{
				ll pf=p[u][i-j]*f[v][j]%mod;
				p[u][i]+=pf;
				ans[u][i]+=pf*j*dif%mod+ans[u][i-j]*f[v][j]%mod;
			}
			p[u][i]%=mod,ans[u][i]%=mod;
		}
		p[u][0]=0;
		siz[u]+=siz[v];
//	cout<<u<<":::"<<p[u][0]<<" "<<p[u][1]<<" "<<p[u][2]<<" "<<p[u][3]<<" "<<p[u][4]<<" "<<p[u][5]<<"\n";
	}
	for(ll i=1;i<=siz[u];++i) sum+=ans[u][i]*ksm(i,mod-2,mod)%mod;
	for(ll E=hd[u];E;E=e[E].nx)
	{
		ll v=e[E].to;
		if(v==fa) continue;
		if(sums==1)
		{
			for(ll i=2;i<=siz[u];++i) f[u][i]=f[v][i-1];
			continue;
		}
		ll x=1;
		while(!f[v][x]) ++x;
//		cout<<u<<"|||"<<x<<"\n";
		for(ll i=1;i<=siz[u]-siz[v]-1;++i)
		{
			tem[i]=p[u][i+x];
			for(ll j=x+1;j<=min(i+x-1,siz[v]);++j)
				tem[i]-=tem[x+i-j]*f[v][j]%mod;
			tem[i]=(tem[i]%mod+mod)%mod;
			tem[i]=tem[i]*ksm(f[v][x],mod-2,mod)%mod;
		}
		for(ll i=1;i<=siz[v];++i)
		{
			ll o=f[v][i]*i%mod;
			for(ll j=1;j<=siz[u]-siz[v]-1;++j)
				f[u][i+1]+=o*tem[j]%mod*inv[i+j]%mod;//
			f[u][i+1]%=mod;
		}
	}
//	cout<<u<<":"<<f[u][0]<<" "<<f[u][1]<<" "<<f[u][2]<<" "<<f[u][3]<<"\n";
//	cout<<u<<":"<<p[u][0]<<" "<<p[u][1]<<" "<<p[u][2]<<" "<<p[u][3]<<" "<<p[u][4]<<" "<<p[u][5]<<"\n";
}
ll n,u,v;
ll cid,T;
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	in(cid),in(T);
	for(ll i=1;i<=10000;++i) inv[i]=ksm(i,mod-2,mod);
	while(T--)
	{
		in(n);
		for(ll i=0;i<=n;++i)
			for(ll j=0;j<=n;++j) ans[i][j]=p[i][j]=f[i][j]=0;
		for(ll i=1;i<n;++i) in(u),in(v),slj(u,v);
		dfsp(1,0);
		dfs(1,0);
		clear(n);
		out(sum%mod),endl;
		sum=0;
	}
	return 0;
}
