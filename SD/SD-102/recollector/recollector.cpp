#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005,mod=998244353;
inline int qread(){
	#define qr qread()
	int x=0,c=getchar(),t=1;
	while(c<'0'||c>'9'){
		t^=(c=='-');
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=(x<<3)+(x<<1)+c-'0';
		c=getchar();
	}
	return (t?x:-x);
}
inline void qwrite(int x){
	#define qw(_) qwrite(_)
	#define qws(_) qw(_),putchar(' ')
	#define qwe(_) qw(_),putchar('\n')
	if(x<0) putchar('-'),x=-x;
	if(x>9) qw(x/10);
	putchar(x%10+'0');
	return;
}
inline int qpow(int x,int p,int mod){
	int t=1;
	while(p>1){
		if(p&1) t=(t*x)%mod;
		x=(x*x)%mod;
		p>>=1;
	}
	return (x*t)%mod;
}
vector<int>e[N],leaf[N];
int sz[N],f[N],len[N][N],p[N][N],sum[N],dp[N][N];
inline int dfs(int u,int fa){
	f[u]=fa;
	if(e[u].size()==1){
		int cnt=0;
		while(fa){
			leaf[fa].push_back(u);
			len[fa][u]=++cnt;
			fa=f[fa];
		}
		return 1;
	}
	int cnt=0;
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==fa) continue;
		cnt+=dfs(v,u);
	}
//	sz[u]=cnt;
	return cnt+1;
}
inline void solve(int u,int dep){
	if(u==1)
		dp[u][0]=1;
	else
		dp[u][0]=(sum[f[u]]*dp[f[u]][0])%mod;
	for(int i=1;i<=dep;i++){
		dp[u][i]=((sum[f[u]]*dp[f[u]][i])%mod+((mod-sum[f[u]]+1)*dp[f[u]][i-1])%mod)%mod;
//		qws(sum[u]);
//		qwe(dp[f[u]][i]);
	}
	for(int i=0;i<e[u].size();i++){
		int v=e[u][i];
		if(v==f[u]) continue;
		solve(v,dep+1);
	}
	return;
}
signed main(){//我怎么这么失败 ,day1挂零了捏 
//	qw((117ll*qpow(20,mod-2,mod))%mod);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=qr,T=qr;
//	int T=1;
	dp[0][0]=1;
	dp[1][0]=1;
	while(T--){
		int n=qr;
		memset(e,0,sizeof(e));
		memset(leaf,0,sizeof(leaf));
		for(int i=2;i<=n;i++){
			int u=qr,v=qr;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1,0);
		for(int u=1;u<=n;u++){
			for(int i=0;i<leaf[u].size();i++){
				int v=leaf[u][i];
				sz[u]+=len[u][v];
//				qwe(len[u][v]);
			}
//			qwe(tmp[u]);
		}
		for(int u=1;u<=n;u++){
			if(e[u].size()==1){
				int fa=f[u];
				p[fa][u]=qpow(sz[fa],mod-2,mod)%mod;
				while(f[fa]||fa){
//					p[f[fa]][fa]=((p[fa][s]*len[f[fa]][u]%mod)*qpow(sz[f[fa]],mod-2,mod))%mod;
					p[f[fa]][u]=p[fa][u]*(len[f[fa]][u])%mod*qpow(sz[f[fa]],mod-2,mod)%mod;
					p[f[fa]][u]=(p[f[fa]][u]*len[f[fa]][u])%mod;
					fa=f[fa];
				}
			}
		}
		for(int u=1;u<=n;u++){
//			qwe(u);
			for(int i=0;i<leaf[u].size();i++){
				int v=leaf[u][i];
				sum[u]+=p[u][v];
				sum[u]%=mod;
//				qwe(p[u][v]);
			}
//			sum[u]%=mod;
//			qwe(sum[u]);
		}
		solve(1,0);
		int ans=0;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				ans=(ans+dp[i][j]*j)%mod;
//				qwe(ans);
			}
		}
		qwe(ans);
	}
	return 0;
}
//怒调3.5h没调出来，是不是我结论推错了。 
/*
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
