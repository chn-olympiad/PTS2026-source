#include <bits/stdc++.h>
using namespace std;
const int N=5010,mod=998244353;
int CID,T,n,f[N][N],g[N][N],h[N],s[N],ans,sz[N],p[N],inv[N];
vector<int> e[N];
int qpow(int a,int b)
{
	int s=1;
	for(;b;b>>=1,a=1ll*a*a%mod)
	{
		if((b&1)) s=1ll*s*a%mod;
	}
	return s;
}
void dfs1(int u,int fa)
{
//	cout<<u<<endl;
	sz[u]=1;
	if(e[u].size()<=1&&u>1)
	{
		f[u][1]=1;
		return;
	}
	g[u][0]=1;
	for(int v:e[u])
	{
		if(v==fa) continue;
		dfs1(v,u);
		for(int i=sz[u];i>=0;i--)
		{
			if(g[u][i]==0) continue;
			for(int j=1;j<=sz[v];j++)
			{
				if(f[v][j]==0) continue;
				g[u][i+j]=(g[u][i+j]+1ll*g[u][i]*f[v][j])%mod;
			}
			g[u][i]=0;
		}
		sz[u]+=sz[v];
	}
//	cout<<u<<endl;
	for(int v:e[u])
	{
		if(v==fa) continue;
//		cout<<" "<<v<<endl;
		int k;
		for(int i=1;i<=sz[v];i++)
		{
			if(f[v][i]>0)
			{
//				cout<<"good\n";
				k=i;
				break;
			}
		}
//		cout<<k<<endl;
		for(int i=0;i<=sz[u];i++) h[i]=g[u][i];
		p[v]=0;
		int iv=qpow(f[v][k],mod-2);
		for(int i=0;i<=sz[u]-sz[v];i++)
		{
			h[i]=1ll*h[i+k]*iv%mod;
			if(h[i]==0) continue;
			for(int j=1;j<=sz[v];j++)
			{
				if(f[v][j]==0) continue;
				int P=1ll*h[i]*f[v][j]%mod*j%mod*inv[i+j]%mod;
				p[v]+=P;
				if(p[v]>=mod) p[v]-=mod;
				f[u][j+1]+=P;
				if(f[u][j+1]>=mod) f[u][j+1]-=mod;
				if(j>k)
				{
					h[i+j]-=1ll*h[i]*f[v][j]%mod;
					if(h[i+j]<0) h[i+j]+=mod;
				}
			}
		}
//		cout<<v<<" "<<p[v]<<endl;
	}
}
void dfs2(int u,int fa)
{
//	cout<<u<<" "<<s[u]<<endl;
	ans+=s[u];
	if(ans>=mod) ans-=mod;
	for(int v:e[u])
	{
		if(v==fa) continue;
		s[v]=s[u]+1-p[v];
		if(s[v]>=mod) s[v]-=mod;
		if(s[v]<0) s[v]+=mod;
		dfs2(v,u);
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>CID>>T;
	while(T--)
	{
		cin>>n;
		if(n==1)
		{
			cout<<"0\n";
			continue;
		}
		inv[1]=1;
		for(int i=2;i<=n;i++) inv[i]=mod-1ll*mod/i*inv[mod%i]%mod;
		for(int i=1;i<=n;i++) e[i].clear();
		for(int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		for(int i=1;i<=n;i++)
		{
			for(int j=0;j<=n;j++) f[i][j]=g[i][j]=0;
		}
//		cout<<1<<endl;
		dfs1(1,0);
//		cout<<1<<endl;
		ans=0;
		dfs2(1,0);
		cout<<ans<<"\n";
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

*/
