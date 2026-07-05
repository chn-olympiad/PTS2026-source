#include <bits/stdc++.h>
using namespace std;

const int N=5005;
const int Mod=998244353;

vector<int> g[N];
long long dp[N][N], sum[N], newsum[N], tmpsum[N], p[N], Inv[N];
int sz[N];

long long ksm(int x,int y)
{
	if(!y)
		return 1;

	long long t=ksm(x,y/2);
	if(y%2==0)
		return t*t%Mod;
	return t*t%Mod*x%Mod;
}

void dfs(int x,int fa)
{
	for(auto to:g[x])
		if(to!=fa)
			dfs(to,x);

	memset(sum,0,sizeof(sum));
	sum[0]=1, sz[x]=1;
	int cntson=0;
	for(auto to:g[x])
		if(to!=fa)
		{
			memset(newsum,0,sizeof(newsum));
			for(int i=0;i<=sz[x];i++)
				if(sum[i])
					for(int j=0;j<=sz[to];j++)
						if(dp[to][j])
							(newsum[i+j] += sum[i]*dp[to][j]) %= Mod;
			memcpy(sum,newsum,sizeof(newsum));
			sz[x] += sz[to];
			cntson++;
		}

	if(cntson==0)
	{
		dp[x][1]=1;
		return;
	}

	memcpy(tmpsum,sum,sizeof(sum));
	for(auto to:g[x])
		if(to!=fa)
		{
			memcpy(sum,tmpsum,sizeof(tmpsum));
			memset(newsum,0,sizeof(newsum));
			int Minpos=-1;
			for(int i=0;i<=sz[to];i++)
				if(dp[to][i])
				{
					Minpos=i;
					break;
				}

			long long inv=ksm(dp[to][Minpos],Mod-2);
			for(int i=0;i<=sz[x]-sz[to];i++)
			{
				newsum[i]=sum[i+Minpos]*inv%Mod;
				if(newsum[i])
					for(int j=Minpos;j<=sz[to];j++)
						(sum[i+j] -= newsum[i]*dp[to][j]) %= Mod;
			}

			for(int i=0;i<=sz[to];i++)
			{
				long long sum=0;
				for(int j=0;j<=sz[x]-sz[to];j++)
					(sum += newsum[j]*Inv[i+j]) %= Mod;
				(dp[x][i+1] += sum*i%Mod*dp[to][i]) %= Mod;
				(p[to] += sum*i%Mod*dp[to][i]) %= Mod;
			}
		}
}

int dep[N];

void calc(int x,int fa)
{
	for(auto to:g[x])
		if(to!=fa)
		{
			p[to] += p[x];
			dep[to]=dep[x]+1;
			calc(to,x);
		}
}

void work()
{
	int n;
	scanf("%d",&n);
	for(int i=1;i<=n+1;i++)
		Inv[i]=ksm(i,Mod-2);

	for(int i=1;i<=n;i++)
		g[i].clear(), g[i].shrink_to_fit();

	for(int i=1;i<n;i++)
	{
		int x,y;
		scanf("%d %d",&x,&y);
		g[x].push_back(y);
		g[y].push_back(x);
	}

	memset(dp,0,sizeof(dp));
	memset(p,0,sizeof(p));
	memset(sz,0,sizeof(sz));
	dfs(1,-1);
	calc(1,-1);
	long long sum=0, ans=0;
	for(int i=1;i<=n;i++)
	{
		sum += dep[i];
		(ans += p[i]) %= Mod;
	}
	printf("%lld\n",((sum-ans)%Mod+Mod)%Mod);
}

int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,T;
	cin >> c >> T;
	while(T--)
		work();
	return 0;
}