#include<bits/stdc++.h>
#define pii  pair<int,int> 
#define pb emplace_back
#define int unsigned int
using namespace std;
const int N=5050,mod=998244353;
inline int add(int a,int b){return ((a+=b)>=mod)?(a-mod):a;}
inline int qpow(int a,int b){
	int res=1;
	while(b){
	  if(b&1)res=1ull*res*a%mod;
	  a=1ull*a*a%mod;
	  b>>=1;
	}
	return res;
}
int n,ans,dp[N],tmp[N],len[N],qwq[N],f[N][N],g[N][N],dep[N],fa[N],siz[N],fac[N],inv[N];
vector<int>e[N];
inline void dfs(int u){
	dep[u]=dep[fa[u]]+1;
	ans=add(ans,dep[u]-1);
	bool son=0;
	for(int v:e[u]){
	  if(v==fa[u])continue;
	  fa[v]=u;
	  dfs(v);
	  son=1;
	}
	siz[u]=qwq[u]=1;
	if(!son){
	  f[u][1]=1;
	  return;
	}
	sort(e[u].begin(),e[u].end(),[&](int x,int y){return siz[x]>siz[y];});
	dp[0]=1;
	for(int v:e[u]){
	  if(v==fa[u])continue;
	  for(int i=0;i<=siz[u];++i)g[v][i]=dp[i];
	  len[v]=siz[u];
	  for(int i=0;i<=siz[u];++i)
	  for(int j=0;j<=siz[v];++j)
		tmp[i+j]=add(tmp[i+j],1ull*dp[i]*f[v][j]%mod);
	  siz[u]+=siz[v];
	  qwq[u]+=qwq[v];
	  for(int i=0;i<=siz[u];++i)dp[i]=tmp[i],tmp[i]=0;
	}
	reverse(e[u].begin(),e[u].end());
	for(int i=1;i<=siz[u];++i)dp[i]=0;
	siz[u]=1,dp[0]=1;
	for(int v:e[u]){
	  if(v==fa[u])continue;
	  for(int i=0;i<=len[v];++i){
		if(!g[v][i])continue;
	  for(int j=0;j<=siz[u];++j){
		if(!dp[j])continue;
	  for(int k=1;k<=siz[v];++k){
		int E=1ull*g[v][i]*dp[j]%mod*f[v][k]%mod*inv[i+j+k]%mod*k%mod;
//		cout<<u<<" "<<v<<" "<<i+j<<" "<<k<<" "<<g[v][i]*dp[j]%mod<<"\n";
		f[u][k+1]=add(f[u][k+1],E);
		ans=add(ans,1ull*E*(mod-qwq[v])%mod);
	  }
	  }
	  }
	  for(int i=0;i<=siz[u];++i)
	  for(int j=0;j<=siz[v];++j)
		tmp[i+j]=add(tmp[i+j],1ull*dp[i]*f[v][j]%mod);
	  siz[u]+=siz[v];
	  for(int i=0;i<=siz[u];++i)dp[i]=tmp[i],tmp[i]=0;
	}
	for(int i=1;i<=siz[u];++i)dp[i]=0;
	siz[u]=1;
	for(int v:e[u]){
	  if(v==fa[u])continue;
	  siz[u]=max(siz[u],siz[v]+1);
	}
}
inline void solve(){
	ans=0;
	cin>>n;
	for(int i=1;i<=n;++i)e[i].clear(),fa[i]=dep[i]=0;
	memset(f,0,sizeof(f));
	memset(g,0,sizeof(g));
	int u,v;
	for(int i=1;i<n;++i){
	  cin>>u>>v;
	  e[u].pb(v);
	  e[v].pb(u);
	}
	dfs(1);
	cout<<ans<<"\n";
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	fac[0]=inv[0]=1;
	for(int i=1;i<N;++i)fac[i]=1ull*fac[i-1]*i%mod;
	inv[N-1]=qpow(fac[N-1],mod-2);
	for(int i=N-2;i>=1;--i)inv[i]=1ull*inv[i+1]*(i+1)%mod;
	for(int i=1;i<N;++i)inv[i]=1ull*inv[i]*fac[i-1]%mod;
	int c,T=1;
	cin>>c>>T;
	while(T--)solve();
	return 0;
}
/*
0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4


0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

感觉像是什么类似树上背包的东西？

f_{i,j} 为第 i 个点，重链长度为 j 的概率

考虑逐个儿子合并，树上背包

时间复杂度 O(n^2)，注意不要写假了。

有点不好维护啊

考虑具体到求出每个儿子的概率
*/