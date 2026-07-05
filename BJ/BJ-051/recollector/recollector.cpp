#include<bits/stdc++.h>
using namespace std;
const int N=5010,P=998244353;
int h[N],ne[N<<1],v[N<<1],cnt,sz[N];
int inv[N],inv2[N],vis[N],t1[N][N],n,ans,dp[N][N],dp2[N];
vector<int> p1[N],d[N],p2[N];
void add(int x,int y)
{
	v[++cnt]=y;
	ne[cnt]=h[x];
	h[x]=cnt;
}
int p(int x,int y)
{
	int r=1;
	while(y)
	{
		if(y&1)
			r=1ll*r*x%P;
		x=1ll*x*x%P;
		y>>=1;
	}
	return r;
}
void dfs(int x,int fa)
{
	sz[x]=1;
	if(v[h[x]]==fa)
	{
		p1[x].push_back(1);
		p2[x].push_back(1);
		return ;
	}
	int i,j,k;
	for(i=h[x];i;i=ne[i])
	{
		int y=v[i];
		if(y==fa)
			continue;
		d[x].push_back(y);
		dfs(y,x);
		sz[x]+=sz[y];
	}
	dp[0][0]=1;
	for(i=0;i<d[x].size();i++)
	{
		int y=d[x][i];
		for(j=0;j<=n;j++)
		{
			dp[i+1][j]=0;
			for(k=0;k<p1[y].size();k++)
			{
				if(j>=p1[y][k])
					dp[i+1][j]=(dp[i+1][j]+1ll*dp[i][j-p1[y][k]]*p2[y][k]%P)%P;
			}
		}
	} 
	for(i=0;i<d[x].size();i++)
	{
		int y=d[x][i];
		for(j=0;j<p1[y].size();j++)
			inv2[j]=p(p2[y][j],P-2);
		for(j=0;j<=n;j++)
		{
			vis[j]=0;
			dp2[j]=dp[d[x].size()][j];
			int ma=n+1,mi,len=p1[y].size();
			for(k=0;k<len;k++)
			{
				if(j>=p1[y][k])
				{
					if(ma>p1[y][k])
					{
						ma=p1[y][k];
						mi=k;
					}
				}
			}
			if(ma==n+1)
				continue;
			for(k=0;k<len;k++)
			{
				if(j>=p1[y][k]&&k!=mi)
					dp2[j]=(dp2[j]-1ll*dp2[j-p1[y][k]]*p2[y][k]%P+P)%P;
			}
			dp2[j-ma]=1ll*dp2[j]*inv2[mi]%P;
			vis[j-ma]=1;
		}
		for(j=0;j<=n;j++)
		{
			if(!vis[j])
				dp2[j]=0;
		}
		int len=p1[y].size();
		for(j=0;j<len;j++)
		{
			int z=0;
			for(k=0;k<=n;k++)
			{
				if(!dp2[k])
					continue;
				z=(z+1ll*dp2[k]*inv[k+p1[y][j]]%P*p1[y][j]%P*p2[y][j]%P)%P;
			}
			if(!t1[x][p1[y][j]+1])
			{
				p1[x].push_back(p1[y][j]+1);
				p2[x].push_back(z);
				t1[x][p1[y][j]+1]=p1[x].size();
				ans=(ans+1ll*z*(sz[x]-sz[y]-1)%P)%P;
			}
			else
			{
				p2[x][t1[x][p1[y][j]+1]-1]=(p2[x][t1[x][p1[y][j]+1]-1]+z)%P;
				ans=(ans+1ll*z*(sz[x]-sz[y]-1)%P)%P;
			}
		}
	} 
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		memset(h,0,sizeof(h));
		memset(t1,0,sizeof(t1));
		cnt=0;
		ans=0;
		int i,x,y;
		cin>>n;
		for(i=1;i<n;i++)
		{
			cin>>x>>y;
			add(x,y);
			add(y,x);
		}
		for(i=1;i<=n;i++)
		{
			inv[i]=p(i,P-2);
			p1[i].clear();
			p2[i].clear();
			d[i].clear();
		}
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
