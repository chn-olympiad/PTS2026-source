#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
#define int long long
using namespace std;
int read(){
	char c=getchar();int res=0,fg=1;
	while(c<'0'&&c>'9'){if(c=='-')fg=-1;c=getchar();}
	while(c>='0'&&c<='9')res=(res<<3)+(res<<1)+(c-'0'),c=getchar();
	return res*fg;
}
void write(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar('0'+x%10);
}
const int maxn=5005;
const int mod=998244353;
int n,m,k,q;
vector<int>G[maxn];
int dp[maxn][maxn],son[maxn],scnt,len[maxn],inv[maxn],g[maxn];
int pre[maxn][maxn],suf[maxn][maxn],sump[maxn],sums[maxn];
int qpow(int x,int y){int r=1;for(;y;y>>=1,x=x*x%mod)if(y&1)r=r*x%mod;return r;}
void dfs(int u,int f){
	bool fg=0;len[u]=0;
	for(int v:G[u]){
		if(v==f)continue;
		dfs(v,u);fg=1;
		len[u]=max(len[u],len[v]+1);
	}
	if(fg){
		scnt=0;
		for(int v:G[u])if(v!=f)son[++scnt]=v;
		int sz=0;suf[scnt+1][0]=pre[0][0]=1;sump[0]=sums[scnt+1]=0;
		for(int i=scnt;i;i--){
			int v=son[i];
			for(int j=0;j<=sz+len[v];j++)suf[i][j]=0;
			for(int j=0;j<=sz;j++){
				for(int k=1;k<=len[v];k++){
					suf[i][j+k]=(suf[i][j+k]+suf[i+1][j]*dp[v][k])%mod;
				}
			}
			sz+=len[v];sums[i]=sz;
		}
		sz=0;
		for(int i=1;i<=scnt;i++){
			int v=son[i];
			for(int j=0;j<=sz+len[v];j++)pre[i][j]=0;
			for(int j=0;j<=sz;j++){
				for(int k=1;k<=len[v];k++){
					pre[i][j+k]=(pre[i][j+k]+pre[i-1][j]*dp[v][k])%mod;
				}
			}
			sz+=len[v];sump[i]=sz;
		}
		for(int i=1;i<=scnt;i++){
			int v=son[i];
			for(int x=1;x<=len[v];x++){
				for(int y=0;y<=sump[i-1];y++){
					for(int z=0;z<=sums[i+1];z++){
						int t=dp[v][x]*x%mod*inv[x+y+z]%mod*pre[i-1][y]%mod*suf[i+1][z]%mod;
						dp[u][x+1]=(dp[u][x+1]+t)%mod;
						g[v]=(g[v]+t)%mod;
					}
				}
			}
		}
	}else{
		dp[u][1]=1;
		len[u]=1;
	}
}
void dfs2(int u,int f){
	for(int v:G[u]){
		if(v==f)continue;
		g[v]=(g[v]+g[u])%mod;
		dfs2(v,u);
	}
}
void solve(){
	for(int i=1;i<=n;i++)G[i].clear();
	for(int i=1;i<=n;i++)memset(dp[i],0,sizeof dp[i]),g[i]=0;
	n=read();
	for(int i=1;i<=n;i++)inv[i]=qpow(i,n-2);
	for(int i=1;i<n;i++){
		int x=read(),y=read();
		G[x].push_back(y);
		G[y].push_back(x);
	}
	dfs(1,0);
	dfs2(1,0);
	int ans=0;
	for(int i=1;i<=n;i++)ans=(ans+g[i])%mod;
	write(ans);putchar('\n');
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C=read(),T=read();
	while(T--)solve();
	return 0;
}
/*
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

*/
