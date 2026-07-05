#include<bits/stdc++.h>
using namespace std;
int test,n,vis[5010],f[5010][5010],d[5010],g[5010][5010],h[5010][5010],cob[5010],now[5010],inv[5010],liu[5010],sz[5010];
vector<int> edges[5010],son[5010];
const int P=998244353;
inline void dfs(int x)
{
	vis[x]=1;
	d[x]=1;sz[x]=1;
	for(auto y:edges[x]) if(!vis[y])
	{
		son[x].push_back(y);
		dfs(y);
		d[x]=max(d[x],d[y]+1);
		sz[x]+=sz[y];
	}
	int sz=son[x].size(),sum=0;
	for(int i=0;i<=sz;i++)
		for(int j=0;j<=n;j++) g[i][j]=h[i][j]=0;
	g[0][0]=h[0][0]=1;
	for(int i=0;i<sz;i++)
	{
		for(int j=0;j<=sum;j++)
			for(int k=0;k<=d[son[x][i]];k++)
				g[i+1][j+k]=(g[i+1][j+k]+1LL*g[i][j]*f[son[x][i]][k]%P)%P;
		sum+=d[son[x][i]];
	}
	now[0]=0;
	for(int i=1;i<=sz;i++) now[i]=now[i-1]+d[son[x][i-1]];
	sum=0;
	for(int i=0;i<sz;i++)
	{
		for(int j=0;j<=sum;j++)
			for(int k=1;k<=d[son[x][sz-i-1]];k++)
				h[i+1][j+k]=(h[i+1][j+k]+1LL*h[i][j]*f[son[x][sz-i-1]][k]%P)%P;
		sum+=d[son[x][sz-i-1]];
	}
	for(int i=0;i<=sum+1;i++) f[x][i]=0;
	for(int i=0;i<sz;i++)
	{
		for(int j=0;j<=n;j++) cob[j]=0;
		for(int j=i;j<=now[i];j++)
			for(int k=sz-i-1;k<=now[sz]-now[i+1];k++)
				cob[j+k]=(cob[j+k]+1LL*g[i][j]*h[sz-i-1][k]%P)%P;
		for(int j=1;j<=d[son[x][i]];j++)
			for(int k=0;k<=sum-d[son[x][i]];k++)
			{
				f[x][j+1]=(f[x][j+1]+1LL*f[son[x][i]][j]*cob[k]%P*j%P*inv[j+k]%P)%P;
				liu[son[x][i]]=(liu[son[x][i]]+1LL*f[son[x][i]][j]*cob[k]%P*j%P*inv[j+k]%P)%P;
			}
	}
	if(sz==0) f[x][1]=1;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%*d%d",&test);
	inv[1]=1;
	for(int i=2;i<=5000;i++) inv[i]=1LL*(P-P/i)*inv[P%i]%P;
	for(;test--;)
	{
		scanf("%d",&n);
		for(int i=1;i<=n;i++) edges[i].clear(),vis[i]=0,son[i].clear(),liu[i]=0;
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) f[i][j]=0;
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			edges[u].push_back(v);
			edges[v].push_back(u);
		}
		dfs(1);
		int ans=0;
		for(int i=2;i<=n;i++) ans=(ans+1LL*(1-liu[i]+P)*sz[i]%P)%P;
		printf("%d\n",ans);
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
