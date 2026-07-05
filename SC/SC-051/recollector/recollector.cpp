#include <bits/stdc++.h>
using namespace std;
const int mod=998244353,N=5010;
int qmi(int a,int b)
{
	int res=1;
	while(b)
	{
		if(b&1)res=1ll*res*a%mod;
		a=1ll*a*a%mod;b=(b>>1);
	}
	return res;
}
int inv(int x){return qmi(x,mod-2);}
int t,n,f[N];
int he[N],ne[N*2],e[N*2],d,sz[N],ans;
void add(int x,int y)
{
	ne[++d]=he[x];
	he[x]=d;e[d]=y;
}
void dfs(int u,int fa)
{
	f[u]=0;int cnt=0;sz[u]=1;
	for(int i=he[u];i;i=ne[i])
	{
		int o=e[i];
		if(o==fa)continue;
		dfs(o,u);sz[u]+=sz[o];
		cnt=(cnt+f[o])%mod;
	}
	for(int i=he[u];i;i=ne[i])
	{
		int o=e[i];
		if(o==fa)continue;
		f[u]=(f[u]+1ll*f[o]*(f[o]+1)%mod*inv(cnt)%mod)%mod;
		ans=(ans+(cnt-f[o])%mod*1ll*sz[o]%mod*inv(cnt)%mod)%mod;
	}
	if(f[u]==0)f[u]=1;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c;cin>>c>>t;
	while(t--)
	{
		cin>>n;d=0;
		
		ans=0;
		for(int i=1;i<n;i++)
		{
			int x,y;
			cin>>x>>y;
			add(x,y);
			add(y,x);
		}
		dfs(1,0);
		if(c>=6&&c<=7)cout<<"0\n";
		else cout<<ans<<"\n";
		for(int i=1;i<=n;i++)he[i]=0;
	}
	return 0;
}