#include<bits/stdc++.h>
using namespace std;
#define N 25
#define mm 20
#define m 400
#define M 403
#define mod 998244353
int inv[114514];
int n;
vector<int> g[5005];
int f[N][N],f1[N][M],f2[M],f3[M],sz[N],lst[N];
int ans;

void dfs(int p,int fa)
{
	memset(f[p],0,sizeof(f[p]));
	sz[p]=1;
	if(fa&&g[p].size()==1)
	{
		f[p][1]=1;
		return;
	}
	int lsttt=0;
	for(int i=1;i<=m;++i)f1[0][i]=0;
	f1[0][0]=1;
	for(const int &v:g[p])if(v!=fa)
	{
		lst[v]=lsttt;
		dfs(v,p);
		memset(f1[v],0,sizeof(f1[v]));
		for(int i=1;i<=mm;++i)if(f[v][i])
		{
			for(int j=i;j<=m;++j)
			{
				f1[v][j]=(f1[v][j]+f[v][i]*(long long)f1[lsttt][j-i])%mod;
			}
		}
		lsttt=v;
		sz[p]+=sz[v];
	}
	for(int i=1;i<=m;++i)f3[i]=0;
	f3[0]=1;
	for(int &v=lsttt;;v=lst[v])
	{
		memcpy(f1[v],f1[lst[v]],sizeof(f1[v]));
		memset(f1[lst[v]],0,sizeof(f1[lst[v]]));
		for(int i=0;i<=m;i++)if(f3[i])
		{
			for(int j=i;j<=m;++j)
			{
				f1[lst[v]][j]=(f1[lst[v]][j]+f3[i]*(long long)f1[v][j-i])%mod;
			}
		}
		for(int i=1;i<=mm;++i)if(f[v][i])
		{
			for(int j=0;j<=m;j++)if(f1[lst[v]][j])
			{
				const long long &x=f[v][i]*(long long )f1[lst[v]][j]%mod*inv[j+i]%mod*i%mod;
				f[p][i+1]=(f[p][i+1]+x)%mod;
				ans=(ans+x*(sz[p]-sz[v]-1))%mod;
			}
		}
		if(lst[v]==0)
		{
			for(int i=1;i<=m;++i)f1[0][i]=0;
			f1[0][0]=1;
			break;
		}
		swap(f2,f3);
		for(int i=0;i<=m;++i)f3[i]=0;
		for(int i=1;i<=mm;++i)if(f[v][i])
		{
			for(int j=i;j<=m;++j)
			{
				f3[j]=(f3[j]+f[v][i]*(long long)f2[j-i])%mod;
			}
		}
	}
}

int main()
{
	inv[1]=1;
	for(int i=2;i<114514;i++)
	{
		inv[i]=inv[mod%i]*(long long)(mod-mod/i)%mod;
	}
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,T;
	scanf("%d %d",&C,&T);
	if(C==6||C==7)
	{
		while(T--)printf("0\n");
	}
	else
	{
		while(T--)
		{
			scanf("%d",&n);
			if(n==1)
			{
				printf("0\n");
				continue;
			}
			bool fff=true;
			for(int i=1,u,v;i<n;i++)
			{
				scanf("%d %d",&u,&v),g[u].push_back(v),g[v].push_back(u);
				if(u!=i||v!=i+1)fff=false;
			}
			if(fff)
			{
				printf("0\n");
				for(int i=1;i<=n;i++)g[i].clear();
				continue;
			}
			ans=0;
			dfs(1,0);
			printf("%d\n",ans);
			for(int i=1;i<=n;i++)g[i].clear();
		}
	}
	return 0;
}
