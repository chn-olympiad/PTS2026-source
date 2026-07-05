#include<bits/stdc++.h>
#define pb push_back
using namespace std;
const int N=5010;
const int mod=998244353;
int qpo(int a,int b)
{
	int r=1;
	while(b)
	{
		if(b&1) r=1ll*r*a%mod;
		a=1ll*a*a%mod,b>>=1;
	}
	return r;
}
void add(int &a,int b) {a+=b;if(a>=mod)a-=mod;}
int n,s[N],f[N][N],res,g[N],h[N],iv[N];
vector <int> e[N];
void dfs(int u,int fat)
{
	for(int v:e[u]) if(v!=fat) dfs(v,u);
	g[0]=s[u]=1;
	for(int v:e[u]) if(v!=fat)
	{
		for(int i=s[u]+s[v]-1;i>=0;i--)
		{
			g[i]=0;
			for(int j=max(i-s[u]+1,1);j<=s[v]&&j<=i;j++)
				add(g[i],1ll*g[i-j]*f[v][j]%mod);
		}
		s[u]+=s[v];
	}
	for(int i=0;i<=s[u];i++) f[u][i]=0;
	if(s[u]==1) {f[u][1]=1; return;}
	for(int v:e[u]) if(v!=fat)
	{
		int k=1,inv;
		while(!f[v][k]) k++;
		inv=qpo(f[v][k],mod-2);
		for(int i=0;i<s[u]-s[v];i++)
		{
			h[i]=g[i+k];
			for(int j=k+1;j<=s[v]&&j<=i+k;j++) add(h[i],mod-1ll*h[i+k-j]*f[v][j]%mod);
			h[i]=1ll*h[i]*inv%mod;
		}
		int sp=0;
		for(int i=1;i<=s[v];i++)
		{
			int p=0;
			for(int j=0;j<s[u]-s[v];j++) add(p,1ll*i*h[j]%mod*iv[i+j]%mod);
			p=1ll*p*f[v][i]%mod,add(f[u][i+1],p),add(sp,p);
		}
		add(res,1ll*sp*s[v]%mod);
	}
}
void sol()
{
	cin>>n,res=0;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1,u,v;i<n;i++) cin>>u>>v,e[u].pb(v),e[v].pb(u);
	dfs(1,0),res=mod-res;
	for(int i=1;i<=n;i++) res=(res+s[i]-1)%mod;
	cout<<res<<'\n';
}
int main()
{
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout); 
	int KSCD_,TT; cin>>KSCD_>>TT,iv[1]=1;
	for(int i=2;i<N;i++) iv[i]=mod-1ll*(mod/i)*iv[mod%i]%mod;
	while(TT--) sol();
	return 0;
}
