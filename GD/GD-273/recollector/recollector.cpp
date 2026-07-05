#include<bits/stdc++.h>
#define pb push_back
using namespace std;
const int N=5007;
const int Mod=998244353;
int n;
vector<int>edge[N];
int pre[N][N];
int suf[N][N];
int f[N];
int g[N][N];
int dep[N];
int psiz[N],fsiz[N];
int inv[N];
int all[N];
int ans[N];
inline void add(int &x,int y)
{
	x+=y;
	if(x>=Mod)x-=Mod;
}
inline void dfs(int x,int fa)
{
	if(edge[x].size()==1&&x!=1)
	{
		dep[x]=1;
		g[x][1]=1;
		return;
	}
	vector<int>son;
	son.pb(0);
	dep[x]=1;
	for(int v:edge[x])
	{
		if(v==fa)continue;
		son.pb(v);
		dfs(v,x);
		dep[x]=max(dep[x],dep[v]+1);
	}
	int len=edge[x].size()-1+(x==1);
	psiz[0]=0;
	pre[0][0]=1;
	for(int TT=1;TT<=len;TT++)
	{
		int v=son[TT];
		for(int i=0;i<=psiz[TT-1];i++)
		{
			for(int j=1;j<=dep[v];j++)
			{
				add(pre[TT][i+j],1ll*pre[TT-1][i]*g[v][j]%Mod);
			}
		}
		psiz[TT]=psiz[TT-1]+dep[v];
	}
	fsiz[len+1]=0;
	suf[len+1][0]=1;
	for(int TT=len;TT;TT--)
	{
		int v=son[TT];
		for(int i=0;i<=fsiz[TT+1];i++)
		{
			for(int j=1;j<=dep[v];j++)
			{
				add(suf[TT][i+j],1ll*suf[TT+1][i]*g[v][j]%Mod);
			}
		}
		fsiz[TT]=fsiz[TT+1]+dep[v];
	}
	for(int TT=1;TT<=len;TT++)
	{
		int v=son[TT];
		for(int i=0;i<=psiz[TT-1];i++)
		{
			for(int j=0;j<=fsiz[TT+1];j++)
			{
				add(all[i+j],1ll*pre[TT-1][i]*suf[TT+1][j]%Mod);
			}
		}
		for(int i=0;i<=psiz[TT-1]+fsiz[TT+1];i++)
		{
			for(int j=1;j<=dep[v];j++)
			{
				add(f[v],1ll*g[v][j]*all[i]%Mod*j%Mod*inv[i+j]%Mod);
				add(g[x][j+1],1ll*g[v][j]*all[i]%Mod*j%Mod*inv[i+j]%Mod);
			}
		}
		for(int i=0;i<=psiz[TT-1]+fsiz[TT+1];i++)all[i]=0; 
	}
	for(int TT=0;TT<=len+1;TT++)
	{
		for(int i=0;i<=fsiz[TT];i++)
			suf[TT][i]=0;
		for(int i=0;i<=psiz[TT];i++)
			pre[TT][i]=0;
		fsiz[TT]=psiz[TT]=0;
	}
}
inline void getans(int x,int fa)
{
	for(int v:edge[x])
	{
		if(v==fa)continue;
		ans[v]=(ans[x]+1-f[v]+Mod)%Mod;
		getans(v,x);
	}
}
inline void solve(int Tid)
{
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int x,y;
		cin>>x>>y;
		edge[x].pb(y);
		edge[y].pb(x);
	}
	dfs(1,0);
	getans(1,0);
	int out=0;
	for(int i=1;i<=n;i++)
	{
		add(out,ans[i]);
	}
	cout<<out<<'\n';
	for(int i=1;i<=n;i++)
	{
		edge[i].clear();
		dep[i]=f[i]=0;
		for(int j=1;j<=n;j++)
			g[i][j]=0;
	}
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	inv[1]=1;
	for(int i=2;i<N;i++)inv[i]=1ll*inv[Mod%i]*(Mod-Mod/i)%Mod;
	int Tid,T;
	cin>>Tid>>T;
	while(T--)solve(Tid);
}
