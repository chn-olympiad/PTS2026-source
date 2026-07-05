#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define eb emplace_back
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define per(i,y,x) for(int i=(y);i>=(x);i--)
#define debug(...) fprintf(stderr,__VA_ARGS__)
bool memst;
namespace IsaacX
{
	#define N 5005
	#define mod 998244353
	inline void Add(int &x,int y){x+=y;(x>=mod)&&(x-=mod);}
	inline int add(int x,int y){return x+y>=mod?x+y-mod:x+y;}
	int n,inv[N];
	int tot,head[N];
	struct Edge{int next,to;}e[N<<1];
	void add_edge(int u,int v){e[++tot]={head[u],v};head[u]=tot;}
	int ped[N],siz[N],ssiz[N];
	int son[N],id[N];
	vector<int>s[N];
	void dfs(int u,int fa)
	{
		ssiz[u]=1;
		for(int i=head[u];i;i=e[i].next)
		{
			int v=e[i].to;if(v==fa) continue;
			s[u].eb(v);id[v]=son[u]++;
			dfs(v,u);siz[u]+=ped[v];ssiz[u]+=ssiz[v];
			ped[u]=max(ped[u],ped[v]);
		}
		ped[u]++;
	}
	int g[N][N],ans;
	void dfs1(int u,int fa)
	{
		int F[siz[u]+1],G[ped[u]+1][siz[u]+1],H[son[u]][siz[u]+1];
		int FF[siz[u]+1],GG[ped[u]+1][siz[u]+1],HH[son[u]][siz[u]+1];
		memset(F,0,sizeof F);memset(G,0,sizeof G);memset(H,0,sizeof H);
		memset(FF,0,sizeof FF);memset(GG,0,sizeof GG);memset(HH,0,sizeof HH);
		ped[u]=siz[u]=0;F[0]=1;
		for(int i=head[u];i;i=e[i].next)
		{
			int v=e[i].to;if(v==fa) continue;
			dfs1(v,u);
			rep(y,1,ped[v]) if(g[v][y]) rep(x,0,siz[u]) 
			{
				Add(FF[x+y],1ll*F[x]*g[v][y]%mod);
				Add(GG[y][x+y],1ll*y*F[x]%mod*g[v][y]%mod);
				Add(HH[id[v]][x+y],1ll*y*F[x]%mod*g[v][y]%mod);
				rep(z,1,ped[u]) Add(GG[z][x+y],1ll*G[z][x]*g[v][y]%mod);
				rep(z,0,son[u]-1) Add(HH[z][x+y],1ll*H[z][x]*g[v][y]%mod);
			}
			siz[u]+=ped[v];ped[u]=max(ped[u],ped[v]);
			rep(x,0,siz[u])
			{
				F[x]=FF[x];FF[x]=0;
				rep(z,0,ped[u]) G[z][x]=GG[z][x],GG[z][x]=0;
				rep(z,0,son[u]-1) H[z][x]=HH[z][x],HH[z][x]=0;
			}
		}
		if(!ped[u]) g[u][1]=1;
		else
		{
			rep(i,1,ped[u]) rep(j,i,siz[u])
				Add(g[u][i+1],1ll*G[i][j]*inv[j]%mod);
			int sum=0;
			rep(i,0,son[u]-1)
			{
				int P=0;
				rep(j,1,siz[u])
					Add(P,1ll*H[i][j]*inv[j]%mod);
				Add(ans,1ll*add(1,mod-P)*ssiz[s[u][i]]%mod);
			}
		}
		ped[u]++;
	}
	void clr()
	{
		tot=ans=0;memset(head,0,n+1<<2);
		rep(i,0,n)
		{
			ped[i]=siz[i]=ssiz[i]=son[i]=0;
			rep(j,0,n) g[i][j]=0;s[i].clear();
		}
	}
	void solve1()
	{
		printf("0\n");
		clr();
	}
	void solve()
	{
		scanf("%d",&n);
		inv[0]=inv[1]=1;
		rep(i,2,n) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
		bool chain=1;
		rep(i,1,n-1)
		{
			int x,y;scanf("%d%d",&x,&y);
			chain&=(x==i&&y==i+1);
			add_edge(x,y);add_edge(y,x);
		}
		if(chain) return solve1();
		dfs(1,0);dfs1(1,0);
		printf("%d\n",ans);clr();
	}
	void MAIN()
	{
		int TEST,T;scanf("%d%d",&TEST,&T);
		while(T--) solve();
	}
}bool memed;
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	IsaacX::MAIN();
	debug("%.2lfms %.2lfMB",1000.*clock()/CLOCKS_PER_SEC,
		abs(&memst-&memed)/1024./1024);
}