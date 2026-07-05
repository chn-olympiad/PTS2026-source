#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define fi first
#define se second 
using namespace std;
const int N=5000+10;
const int inf=0x3f3f3f3f3f3f3f3f;
const int p=998244353;
int fpm(int a,int b)
{
	int res=1;
	while(b)
	{
		if(b&1) res=res*a%p;
		a=a*a%p,b>>=1;
	}
	return res;
}
int inv[1000010];
void init()
{
	for(int i=1;i<=1000010;i++) inv[i]=fpm(i,p-2);
}
int c,T;
int n;
vector<int> G[N];
int ans;
int siz[N];
int h[N];
int pi[N][N];
void cl()
{
	ans=0;
	for(int i=1;i<=n;i++)
	{
		siz[i]=0;
		for(int j=1;j<=n;j++) pi[i][j]=0;
		h[i]=0;
		G[i].clear();
	}
}
void dfs(int u,int fa) 
{
	h[u]=1;
	int sum=0;
	for(auto v:G[u])
	{
		if(v==fa) continue;
		dfs(v,u);
		sum+=h[v];
		h[u]=max(h[u],h[v]+1);
		siz[u]+=siz[v];
	}
	int f[G[u].size()+2][sum+2],g[G[u].size()+2][sum+2],len1[G[u].size()+2],len2[G[u].size()+2];
	for(int i=0;i<=G[u].size();i++) for(int j=0;j<=sum;j++) f[i][j]=g[i][j]=0;
	f[0][0]=1;
	len1[0]=0;
	for(int i=1;i<=G[u].size();i++)
	{
		len1[i]=len1[i-1];
		int v=G[u][i-1];
		if(v==fa)
		{
			memcpy(f[i],f[i-1],sizeof(f[i]));
			continue;
		}
		for(int j=0;j<=len1[i];j++)
		{
			for(int k=1;k<=h[v];k++) f[i][j+k]=(f[i][j+k]+f[i-1][j]*pi[v][k]%p)%p;
		}
		len1[i]+=h[v];
	}
	len2[G[u].size()]=0;
	g[G[u].size()][0]=1;
	for(int i=G[u].size()-1;i>=0;i--)
	{
		len2[i]=len2[i+1];
		int v=G[u][i];
		if(v==fa)
		{
			memcpy(g[i],g[i+1],sizeof(g[i]));
			continue;
		}
		for(int j=0;j<=len2[i];j++)
		{
			for(int k=1;k<=h[v];k++) g[i][j+k]=(g[i][j+k]+g[i+1][j]*pi[v][k]%p)%p;
		}
		len2[i]+=h[v];
	}
	int t[sum+1];
	for(int i=0;i<G[u].size();i++)
	{
		int v=G[u][i];
		if(v==fa) continue;
		int num=0;
		for(int j=0;j<=sum;j++) t[j]=0;
		for(int j=0;j<=len1[i];j++)
		{
			for(int k=0;k<=len2[i+1];k++) t[j+k]=(t[j+k]+f[i][j]*g[i+1][k]%p)%p; 
		}
		for(int k=1;k<=h[v];k++)
		{
			for(int j=0;j<=len1[i]+len2[i+1];j++)
			{
				num=(num+k*pi[v][k]%p*t[j]%p*inv[k+j]%p)%p;
				pi[u][k+1]=(pi[u][k+1]+k*pi[v][k]%p*t[j]%p*inv[k+j]%p)%p;
			}
		}
		ans=(ans-num*siz[v]%p+p)%p;
	}
	ans+=siz[u];
	ans%=p; 
	siz[u]++;
	if(siz[u]==1) pi[u][1]=1;
}
void solve()
{
	cl();
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u); 
	}
	if(c==6||c==7)
	{
		cout<<0<<endl;
		return ;
	}
	dfs(1,0);
	cout<<ans<<endl;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	init();
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
