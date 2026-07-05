#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5010;
const ll mod=998244353;
int c,t,n;
vector<int> e[N],ef[N];
int s[N],h[N],pre[N],nxt[N],ps[N],ns[N];
ll inv[N];
ll f[N][N],g[N][N],p[N][N],res=0;
ll ku(ll a,ll b)
{
	ll ans=1;
	while(b)
	{
		if(b&1) ans=ans*a%mod;
		a=a*a%mod;b>>=1;
	}
	return ans;
}
void init()
{
	for(int i=1;i<=n;i++) e[i].clear(),ef[i].clear();
	for(int i=0;i<=n;i++) ps[i]=ns[i]=s[i]=h[i]=pre[i]=nxt[i]=0;
	for(int i=0;i<=n+1;i++)
	{
		for(int j=0;j<=n+1;j++)
		{
			f[i][j]=g[i][j]=p[i][j]=0;
		}
	}
}
ll tmp[N];
struct ntt
{
	ll f[N],g[N];int r[N];
	void change(ll *a,int len)
	{
		for(int i=0;i<len;i++)
		{
			r[i]=((r[i>>1]>>1)|(i&1?len/2:0));
			if(i<r[i]) swap(a[i],a[r[i]]);
		}
	}
	void NTT(ll *a,ll *b,int len)
	{
		change(a,len);change(b,len);
		for(int h=2;h<=len;h<<=1)
		{
			int mid=h/2;
			ll w=ku(3,(mod-1)/h);
			for(int i=0;i<len;i+=h)
			{
				ll wn=1;
				for(int j=i;j<i+mid;j++)
				{
					ll t=wn*a[j+mid]%mod;
					a[j+mid]=((a[j]-t)%mod+mod)%mod;
					a[j]=(a[j]+t)%mod;
					t=wn*b[j+mid]%mod;
					b[j+mid]=((b[j]-t)%mod+mod)%mod;
					b[j]=(b[j]+t)%mod;
					wn=wn*w%mod;
				}
			}
		}
	}
	void INTT(ll *a,int len)
	{
		change(a,len);
		for(int h=2;h<=len;h<<=1)
		{
			int mid=h/2;
			ll w=ku(3,mod-1-(mod-1)/h);
			for(int i=0;i<len;i+=h)
			{
				ll wn=1;
				for(int j=i;j<i+mid;j++)
				{
					ll t=wn*a[j+mid]%mod;
					a[j+mid]=((a[j]-t)%mod+mod)%mod;
					a[j]=(a[j]+t)%mod;
					wn=wn*w%mod;
				}
			}
		}
		ll inv=ku(len,mod-2);
		for(int i=0;i<len;i++) a[i]=a[i]*inv%mod;
	}
	void times(ll *a,int n,ll *b,int m,ll *c)
	{
		int len=(1<<(__lg(n+m-2)+1));
		for(int i=0;i<len;i++) f[i]=g[i]=0;
		for(int i=0;i<n;i++) f[i]=a[i];for(int i=0;i<m;i++) g[i]=b[i];
		NTT(f,g,len);
		for(int i=0;i<len;i++) f[i]=f[i]*g[i]%mod;
		INTT(f,len);
		for(int i=0;i<n+m-1;i++) c[i]=f[i];
	}
}nt;
void dfs(int x,int from)
{
	g[0][0]=1;p[0][0]=1;int la=0,sum=0;s[x]=1;int cnt=0;h[x]=1;
	for(auto y:e[x])
	{
		if(y==from) continue;cnt++;
		dfs(y,x);pre[y]=la;s[x]+=s[y];
		for(int i=0;i<=sum;i++)
		{
			if(g[la][i]==0) continue;
			for(int j=0;j<=h[y];j++)
			{
				g[y][i+j]=(g[y][i+j]+g[la][i]*f[y][j])%mod;
			}
		}
		sum+=h[y];h[x]=max(h[x],h[y]+1);la=y;ps[y]=sum;
	}
	if(!cnt)
	{
		f[x][1]=1;return;
	}
	la=0;sum=0;
	for(auto y:ef[x])
	{
		if(y==from) continue;
		nxt[y]=la;
		for(int i=0;i<=sum;i++)
		{
			if(p[la][i]==0) continue;
			for(int j=0;j<=h[y];j++)
			{
				p[y][i+j]=(p[y][i+j]+p[la][i]*f[y][j])%mod;
			}
		}
		sum+=h[y];la=y;ns[y]=sum;
	}
	for(auto y:e[x])
	{
		if(y==from) continue;
		for(int j=0;j<=ps[pre[y]]+ns[nxt[y]];j++) tmp[j]=0;
		nt.times(g[pre[y]],ps[pre[y]]+1,p[nxt[y]],ns[nxt[y]]+1,tmp);
		for(int i=1;i<=h[x];i++)
		{
			for(int j=0;j<=ps[pre[y]]+ns[nxt[y]];j++)
			{
				if(tmp[j]==0) continue;
				f[x][i]=(f[x][i]+f[y][i-1]*tmp[j]%mod*inv[i-1+j]%mod*(i-1)%mod)%mod;
				res=(res+f[y][i-1]*tmp[j]%mod*inv[i-1+j]%mod*s[y]%mod*(i-1)%mod)%mod;
			}
		}
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=5000;i++) inv[i]=ku(i,mod-2);
	scanf("%d%d",&c,&t);
	while(t--)
	{
		scanf("%d",&n);init();
		for(int i=1;i<=n-1;i++)
		{
			int x,y;scanf("%d%d",&x,&y);
			e[x].push_back(y);
			e[y].push_back(x);
		}
		for(int i=1;i<=n;i++)
		{
			ef[i]=e[i];
			reverse(ef[i].begin(),ef[i].end());
		}
		res=0;dfs(1,-1);
		res=mod-res;for(int i=2;i<=n;i++) res=(res+s[i])%mod;
		printf("%lld\n",res);
	}
	return 0;
 }