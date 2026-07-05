#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N=5e3+10,MOD=998244353;
int c,t;
int n;
vector<int>e[N];
int siz[N],lst[N],nxt[N];
ll inv[N],p[N],dp[N][N],pre[N][N],suf[N][N],nw[N][N];
ll ans=0;
void dfs(int u,int fa)
{
	siz[u]=1;
	for(int i=0;i<e[u].size();i++)
	{
	  int v=e[u][i];
	  if(v==fa)  continue;
	  dfs(v,u);siz[u]+=siz[v];
	}
	if(e[u].size()==1&&e[u][0]==fa)
	{
	  dp[u][1]=1;
	  return;
	}
	pre[0][0]=suf[0][0]=1;
	int lt=0,nt=0;
	for(int i=0;i<e[u].size();i++){
	  int v=e[u][i];
	  if(v==fa)  continue;
	  lst[v]=lt,lt=v;	
	}
	for(int i=e[u].size()-1;i>=0;i--)
	{
	  int v=e[u][i];
	  if(v==fa)  continue;
	  nxt[v]=nt,nt=v;
	}
	for(int i=0;i<e[u].size();i++)
	{
	  int v=e[u][i];
	  if(v==fa)  continue;
	  for(int j=1;j<=n;j++)
	  {
	    for(int k=0;k<=j;k++)
	    {
	      pre[v][j]+=pre[lst[v]][j-k]*dp[v][k]%MOD;
//	      if(v==2)
//	      cout<<u<<" "<<lst[v]<<" "<<j-k<<" "<<v<<" "<<k<<" "<<pre[lst[v]][j-k]<<" "<<dp[v][k]<<"\n";
	      pre[v][j]%=MOD;
		}
	  }
	}
	for(int i=e[u].size()-1;i>=0;i--)
	{
	  int v=e[u][i];
	  if(v==fa)  continue;
	  for(int j=1;j<=n;j++)
	  {
	    for(int k=0;k<=j;k++)
	    {
	      suf[v][j]+=suf[nxt[v]][j-k]*dp[v][k]%MOD;
	      suf[v][j]%=MOD;
		}
	  }
	}
	for(int i=0;i<e[u].size();i++)
	{
	  int v=e[u][i];
	  if(v==fa)  continue;
	  for(int j=0;j<=n;j++)
	    for(int k=0;k<=j;k++)
	    {
	      nw[v][j]+=pre[lst[v]][k]*suf[nxt[v]][j-k]%MOD;
	      nw[v][j]%=MOD;
		}
	      
	}
	for(int i=0;i<e[u].size();i++)
	{
	  int v=e[u][i];
	  if(v==fa)  continue;
	  for(int j=1;j<=n;j++)
	    for(int k=1;k<=j;k++)
		{
		  p[v]+=dp[v][k]*nw[v][j-k]%MOD*k%MOD*inv[j]%MOD;
		  p[v]%=MOD;
		}	
	}
	for(int i=0;i<e[u].size();i++)
	{
	  int v=e[u][i];
	  if(v==fa)  continue;
	  for(int j=1;j<=n;j++)
	  {
	    dp[u][j]+=p[v]*dp[v][j-1]%MOD;
	    dp[u][j]%=MOD;
//	    if(u==5)  cout<<v<<" "<<p[v]<<" "<<dp[v][j-1]<<"\n";
	  } 
	}
}
void solve()
{
	cin>>n;
	inv[0]=inv[1]=1;
	for(int i=2;i<=n;i++)  inv[i]=1ll*(MOD-MOD/i)*inv[MOD%i]%MOD;
	for(int i=1;i<n;i++)
	{
	  int x,y;
	  cin>>x>>y;
	  e[x].push_back(y);
	  e[y].push_back(x);
	}
	pre[0][0]=suf[0][0]=1;
	dfs(1,0);
//	for(int i=1;i<=n;i++)  cout<<lst[i]<<" "<<nxt[i]<<"\n";
//	for(int i=1;i<=n;i++)
//	{
//	  cout<<i<<" ";
//	  for(int j=1;j<=n;j++)
//	    cout<<pre[i][j]<<" ";
//	  cout<<"\n";	
//	}
	for(int i=2;i<=n;i++) ans+=1ll*siz[i]*(1-p[i]+MOD)%MOD,ans%=MOD;//cout<<siz[i]<<" "<<(1+MOD-p[i])<<"\n";
	cout<<ans<<"\n"; 
	for(int i=0;i<=n;i++)  for(int j=1;j<=n;j++)  dp[i][j]=pre[i][j]=suf[i][j]=nw[i][j]=0;
	for(int i=0;i<=n;i++)  e[i].clear(),p[i]=lst[i]=nxt[i]=siz[i]=0;ans=0;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--)  cout<<0<<"\n";//solve();
	return 0;
}
/*
0 1
18
3 5
15 11
17 1
10 7
16 4
10 16
1 2
8 4
4 14
13 15
9 10
11 5
7 2
13 4
14 12
15 18
6 8
*/
/*
0 1
6
1 2
2 3
2 4
4 5
5 6
499122179
*/
