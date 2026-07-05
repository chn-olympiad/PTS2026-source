#include<bits/stdc++.h>
using namespace std;
const int N=5005,mod=998244353;
int ct,T,n;
int f[N],dep[N],sz[N],son[N];
vector<int> e[N];
long long dp[N][N],g[N];
//状态：dp[i][j] 表示 i 为当前点，j 条轻链出现的概率 
//转移：dp[i][j]=dp[f[i]][j]*(1-g[i])+dp[f[i]][j-1]*g[i]（当 j=0 时无视第二项）
//辅助：g[i] 表示以 i 为儿子的边（即 i<->f[i] 的边）是轻边的概率  
inline long long power(long long a,long long b){
	long long res=1;
	for (;b;b>>=1,a=(a*a)%mod)
		if (b&1) res=(res*a)%mod;
	return res;
}
inline void dfs1(int x){
	sz[x]=1;
	son[x]=-1;
	for (int y:e[x])
		if (!dep[y]){
			dep[y]=dep[x]+1;
			f[y]=x;
			dfs1(y);
			sz[x]+=sz[y];
			if (son[x]==-1||sz[y]>sz[son[x]]) son[x]=y;
		}
}
//inline void dfs3(int x){
//	for (int y:e[x])
//		if (y!=f[x]){
//			to[x]
//			dfs3(y);
//		}
//}
inline void dfs4(int x){
	for (int y:e[x])
		if (y!=f[x]){
			dp[y][0]=dp[x][0]*((1-g[y])%mod+mod)%mod;
			for (int j=1;j<=dep[y];j++)
				dp[y][j]=(dp[x][j]*((1-g[y])%mod+mod)%mod+
						  dp[x][j-1]*g[y]%mod)%mod;
			dfs4(y);
		}
}
inline void clear(){
	for (int i=0;i<=n;i++){
		e[i].clear();
		g[i]=dep[i]=f[i]=sz[i]=0;
		for (int j=1;j<=n;j++)
			dp[i][j]=0;
		son[i]=-1;
	}
}
inline void solve(){
	cin>>n;clear();
	for (int i=1,x,y;i<n;i++){
		cin>>x>>y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	dep[1]=1;dfs1(1);
//	dfs2(1,1);
//	g[1]=0;dfs3(1);

//	g[2]=9*power(20,mod-2);
//	g[3]=11*power(20,mod-2);
//	g[4]=3*power(4,mod-2);
//	g[5]=power(2,mod-2);
//	g[6]=g[4];

//	g[2]=power(3,mod-2);
//	g[3]=2*power(3,mod-2);
//	g[4]=power(2,mod-2);
//	g[5]=power(2,mod-2);
	dp[1][0]=1;dfs4(1);
	long long ans=0;
	for (int i=1;i<=n;i++){
//		cout<<i<<' '<<dep[i]<<':';
		for (int j=0;j<dep[i];j++){
			ans=(ans+dp[i][j]*j)%mod;
//			cout<<dp[i][j]<<' ';
		}
//		cout<<'\n';
	}
	cout<<ans<<'\n';
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>ct>>T;
	while (T--) solve();
	return 0;
}
//0 1
//5
//1 2
//1 3
//2 4
//2 5

//0 1
//8
//1 2
//1 3
//2 4
//2 5
//2 6
//5 7
//3 8


//k*(k+1)/sum
//
//(k1/sum1)*(k2/sum2)*...*((k1+1)/([k]+num))

//[{k}*(k1+1))/({sum}*[k]+{sum}*num)]
