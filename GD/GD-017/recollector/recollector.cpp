#include <iostream>
#include <cstdio>
#include <vector>

using namespace std;

namespace Exber
{

#define p 998244353

inline void add(int &x,int y)
{
	x+=y;
	if(x>=p) x-=p;
}
inline int qpow(int x,int y)
{
	int res=1;
	for(;y>0;y>>=1,x=1ll*x*x%p) res=y&1?1ll*res*x%p:res;
	return res;
}

const int S=5005;

int iv[S];
int n;
vector<int> g[S];
int siz[S],f[S][S],tmp[S],res[S];
int ans;

void dfs(int u,int fa)
{
	siz[u]=0;
	f[u][0]=1;
	for(int v:g[u])
		if(v!=fa)
		{
			dfs(v,u);
			for(int i=0;i<=siz[u]+siz[v];i++) tmp[i]=0;
			for(int i=0;i<=siz[u];i++)
				if(f[u][i]!=0)
				{
					for(int j=1;j<=siz[v];j++)
						add(tmp[i+j],1ll*f[u][i]*f[v][j]%p);
				}
			siz[u]+=siz[v];
			for(int i=0;i<=siz[u];i++) f[u][i]=tmp[i];
		}
	if(siz[u]==0)
	{
		siz[u]=1;
		f[u][0]=0,f[u][1]=1;
		return;
	}
	for(int i=0;i<=siz[u]+1;i++) res[i]=0;
	for(int v:g[u])
		if(v!=fa)
		{
			for(int i=0;i<=siz[u];i++) tmp[i]=f[u][i];
			int lb=-1;
			for(int i=1;i<=siz[v];i++)
				if(f[v][i]!=0)
				{
					lb=i;
					break;
				}
			if(lb==-1) continue;
			int inv=qpow(f[v][lb],p-2);
			int m=siz[u]-siz[v];
			for(int i=0;i<=m;i++)
			{
				tmp[i]=1ll*tmp[i+lb]*inv%p;
				if(tmp[i]!=0)
				{
					for(int j=lb;j<=siz[v];j++) add(tmp[i+j],p-1ll*tmp[i]*f[v][j]%p);
				}
			}
			for(int i=0;i<=m;i++)
			{
				if(tmp[i]!=0)
				{
					for(int j=1;j<=siz[v];j++)
					{
						int pre=1ll*tmp[i]*f[v][j]%p*j%p*iv[i+j]%p;
						add(ans,1ll*pre*(siz[u]-siz[v])%p);
						add(res[j+1],pre);
					}
				}
			}
		}
	siz[u]++;
	for(int i=0;i<=siz[u];i++) f[u][i]=res[i];
}

inline void slove()
{
	cin>>n;
	for(int i=1;i<=n;i++) g[i].clear();
	for(int i=1,x,y;i<=n-1;i++)
	{
		cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	ans=0;
	dfs(1,0);
	cout<<ans<<'\n';
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=S-3;i++) iv[i]=qpow(i,p-2);
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	int c,T;
	cin>>c>>T;
	while(T-->0) slove();
	return 0;
}

}

int main(){return Exber::main();}
