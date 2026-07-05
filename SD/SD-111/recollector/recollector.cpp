#include<bits/stdc++.h>
#define LL long long
using namespace std;
const int N=5010;
const LL mod=998244353;
int rd()
{
	int x=0,y=1;char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')y=-1;
	for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<1)+(x<<3)+(ch^48);
	return x*y;
}
int ct,t,n,sz[N];
vector<int>g[N];
LL f[2][N][N],ga[2][N][N],gb[2][N][N],inv[N];
vector<int>son[N];
void add(LL &x,LL y){x=(x+y)%mod;} 
LL ksm(LL x,LL y)
{
	if(y==0)return 1LL;
	LL res=ksm(x,y/2);res=res*res%mod;
	if(y&1)res=res*x%mod;
	return res; 
}
void dfs(int u,int fa)
{
	for(int i=0;i<=n+1;i++)for(int j=0;j<=n+1;j++)
	{
		ga[1][i][j]=gb[1][i][j]=0;
		ga[0][i][j]=gb[0][i][j]=0;
	}
	int sn=g[u].size();sz[u]=1;
	for(int i=0;i<sn;++i)
	{
		int v=g[u][i];
		if(v==fa)continue;
		dfs(v,u);
		son[u].push_back(v);
		sz[u]+=sz[v];	
	}
	if(sz[u]==1)
	{
		f[0][u][1]=1;
		return;
	}
	sn=son[u].size();
	if(sn==1)
	{
		int v=son[u][0];
		for(int i=2;i<=n;i++)
		{
			f[0][u][i]=f[0][v][i-1];
			f[1][u][i]=f[1][v][i-1];
		}
		return ;
	}
	ga[0][0][0]=gb[0][sn+1][0]=1;
	for(int i=0;i<sn;++i)
	{
		int v=son[u][i];
		for(int j=1;j<=n;++j)
		{
			for(int k=j;k>=1;--k)
			{
				add(ga[0][i+1][j],ga[0][i][j-k]%mod*f[0][v][k]%mod);
				add(ga[1][i+1][j],(ga[1][i][j-k]*f[0][v][k]%mod+ga[0][i][j-k]*f[1][v][k]%mod)%mod);
			}
		}
	} 
	for(int i=sn-1;i>=0;--i)
	{
		int v=son[u][i];
		for(int j=n;j>=1;--j)
		{
			for(int k=j;k>=1;--k)
			{
				add(gb[0][i+1][j],gb[0][i+2][j-k]%mod*f[0][v][k]%mod);
				add(gb[1][i+1][j],(gb[1][i+2][j-k]*f[0][v][k]%mod+gb[0][i+2][j-k]*f[1][v][k]%mod)%mod);
			}
		}
	} 
	for(int i=0;i<sn;i++)
	{
		int v=son[u][i];
		for(int j=2;j<=n;++j)
		{
			for(int k=1;k<=n;++k)
			{
				LL p=0,e=0;
				for(int l=0;l<=k;++l)
				{
					p=(p+ga[0][i][l]*gb[0][i+2][k-l]%mod)%mod;
					e=(e+ga[1][i][l]*gb[0][i+2][k-l]%mod+gb[1][i+2][l]*ga[0][i][k-l]%mod)%mod;
				}
				add(f[0][u][j],f[0][v][j-1]*(j-1)%mod*inv[k+j-1]%mod*p%mod);
				add(f[1][u][j],(j-1)*inv[k+j-1]%mod*(f[0][v][j-1]*e%mod+f[1][v][j-1]*p%mod+f[0][v][j-1]*p%mod*(sz[u]-sz[v]-1)%mod)%mod);
			}
		}
	}
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[0]=inv[1]=1LL;
	for(int i=2;i<N;++i)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
//	printf("%lld\n",5*ksm(2,mod-2)%mod);
	ct=rd();t=rd();
	while(t--)
	{
		n=rd();
		for(int i=1;i<=n;i++)son[i].clear(),g[i].clear();
		for(int i=0;i<=n+2;i++)for(int j=0;j<=n+2;j++) f[0][i][j]=f[1][i][j]=0;
		for(int i=1;i<n;i++)
		{
			int u=rd(),v=rd();
			g[u].push_back(v);g[v].push_back(u); 
		} 
		dfs(1,0);
		LL ans=0;
		for(int i=1;i<=n;i++)
		{
			ans=(ans+f[1][1][i])%mod;
		//	printf("%lld\n",f[1][1][i]);
		}			
		printf("%lld\n",ans);
	}

	return 0;
}
/*
0 1
7
1 2
1 3
1 4
2 5
2 6
2 7
*/
