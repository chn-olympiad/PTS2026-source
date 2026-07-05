#include<bits/stdc++.h>
#define mod 998244353
using namespace std;
int c,t,n,siz[5005],inv[5005];
vector<int>edge[5005];
map<int,int>dp[5005],f[5005],dp1[5005],f1[5005];
void read(int &x)
{
	x=0;
	int w=1;
	char ch=0;
	while('0'>ch||'9'<ch)
	{
		if(ch=='-') w=-1;
		ch=getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	x*=w;
}
long long qpow(long long a,long long b)
{
	long long res=1;
	while(b)
	{
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void dfs(long long o,long long fa)
{
	siz[o]=1;
	long long sum=0;
	for(int v:edge[o])
	{
		if(v==fa) continue;
		dfs(v,o);sum+=siz[v];
	}
	sort(edge[o].begin(),edge[o].end(),[](int x,int y){return siz[x]<siz[y];});
	dp1[0][0]=0;f1[0][0]=1;
	for(int v:edge[o])
	{
		if(v==fa) continue;
		for(int i=siz[o];i>=0;i--)
		{
			if(dp1[i].size()==0) continue;
			
			for(pair<int,int>j:dp[v])
			{
				for(pair<int,int>k:dp1[i])
				{
					(dp1[i+j.first][k.first]+=(1ll*k.second*f[v][j.first]%mod+1ll*dp[v][j.first]*f1[i][k.first]%mod)%mod)%=mod;
					(f1[i+j.first][k.first]+=1ll*f1[i][k.first]*f[v][j.first]%mod)%=mod;
				}
				(dp1[i+j.first][j.first]+=((1ll*(sum+mod-siz[v])%mod*f1[i][0]%mod*f[v][j.first]%mod*j.first%mod+1ll*dp1[i][0]*f[v][j.first]%mod*j.first%mod)%mod+1ll*j.second*f1[i][0]%mod*j.first%mod)%mod)%=mod;
				(f1[i+j.first][j.first]+=1ll*j.first*f1[i][0]%mod*f[v][j.first]%mod)%=mod;
			}
			dp1[i].clear();f1[i].clear();
		}
		siz[o]+=siz[v];
	}
	if(siz[o]==1) dp[o][1]=0,f[o][1]=1;
	for(int j=siz[o];j>=1;j--)
	{
		for(pair<int,int>v:dp1[j])
		{
			if(v.first==0) continue;
			(dp[o][v.first+1]+=1ll*dp1[j][v.first]*inv[j]%mod)%=mod;
			(f[o][v.first+1]+=1ll*f1[j][v.first]*inv[j]%mod)%=mod;
		}
	}
	for(int i=siz[o];i>=0;i--) dp1[i].clear(),f1[i].clear();
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	read(c);read(t);
	while(t--)
	{
		read(n);
		int u,v;
		for(int i=1;i<n;i++)
		{
			read(u);read(v);
			edge[u].push_back(v);
			edge[v].push_back(u);
		}
		for(int i=1;i<=n;i++) inv[i]=qpow(i,mod-2);
		dfs(1,0);
		long long sum=0;
		for(int i=1;i<=n;i++) (sum+=dp[1][i])%=mod;
		printf("%lld\n",sum);
		for(int i=1;i<=n;i++) dp[i].clear(),f[i].clear();
		for(int i=1;i<=n;i++) edge[i].clear();
	}
	
	return 0;
}
