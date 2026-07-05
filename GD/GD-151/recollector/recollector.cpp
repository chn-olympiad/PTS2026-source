#include <bits/stdc++.h>
#define pb push_back
#define fr first
#define sc second
typedef long long ll;
typedef unsigned long long ull;
typedef double db;
typedef long double ldb;
using namespace std;

const ll N=5005,mod=998244353;
ll n,T,testid;
ll bz[N],ans[N],val[N];
vector<ll>sd[N];

ll power(ll x,ll p)
{
	ll re=1;
	while(p)
	{
		if(p&1) re=re*x%mod;
		x=x*x%mod;
		p>>=1;
	}
	return re;
}
#define inv(x) power(x,mod-2)

ll dfs1(ll u,ll fa,ll &p)
{
	ll re=0,sum=0;
	for(ll v:sd[u])
	{
		if(v==fa) continue;
		ll now=dfs1(v,u,p);
		(sum+=now)%=mod;
		if(bz[v]) re=now;
	}
//	if(re==-1) printf("***%d",u),exit(0);
	
//	printf("***%d %d %d %d\n",re,sum,u,fa);
	
	if(re) p=p*re%mod*inv(sum)%mod;
	return re+1;
}
void dfs2(ll u,ll fa,ll sum,ll p)
{
	if(!bz[u] && u>1) sum++;
	(ans[u]+=sum*p%mod)%=mod;
	for(ll v:sd[u])
	{
		if(v==fa) continue;
		dfs2(v,u,sum,p);
	}
}
void dfs(ll u,ll fa,int &ok)
{
	int flag=0,flag2=0;
	for(auto v:sd[u]) 
	{
		if(v==fa) continue;
		dfs(v,u,ok);
		if(bz[v]) 
		{
			if(flag) ok=0;
			flag=1;
		}
		flag2=1;
	}
	if(!flag && flag2) ok=0;
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin>>testid>>T;
	while(T--)
	{
		cin>>n;
		for(int i=1;i<=n;i++) sd[i].clear();
		for(int i=1;i<n;i++)
		{
			ll u,v;
			cin>>u>>v;
			sd[u].pb(v);
			sd[v].pb(u);
		}
		
		if(n>20)
		{
			cout<<0<<'\n';
			continue;
		}
//	for(ll v:sd[1]) cout<<v;return 0;
		
		for(int i=1;i<=n;i++) ans[i]=0;
		for(int s=0;s<1<<n;s++)
		{
			if(s&1) continue;
			for(int i=1;i<=n;i++)
			{
				if(s&(1<<i-1)) bz[i]=1;
				else bz[i]=0;
			}
			
			int ok=1;
			dfs(1,0,ok);
			if(ok==0) continue;
			
//			puts("***");
			
//			for(int i=1;i<=n;i++) printf("%d ",bz[i]);return 0;
//			printf("***%d\n",s);
//			for(int i=1;i<=n;i++) printf("%d ",bz[i]);puts("");
//			return 0;
			
			ll p=1;
			dfs1(1,0,p);
			dfs2(1,0,0,p);
			
			
//			cout<<p<<" "<<p*3%mod;return 0;
//			for(int i=1;i<=n;i++) printf("%d ",ans[i]);puts("");return 0;
			
		}
		
		ll anssum=0;
		for(int i=1;i<=n;i++) (anssum+=ans[i])%=mod;
		cout<<anssum<<'\n';
	}
	return 0;
}

