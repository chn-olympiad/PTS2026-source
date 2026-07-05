#include<cstdio>
#include<vector>
using namespace std;
const int N=5005;
const long long mod=998244353;
int dep[N],t,n=5000,tc,sz[N],lf[N][N],sz1[N];
long long dp[N][N],inv[N],tmp[N],ans;
vector<int> v[N];
long long qpow(long long x,long long y) {
	long long res=1;
	while(y) {
		if(y&1) res=res*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return res;
}
void dfs(int fa,int nw) {
	sz1[nw]=1;
	sz[nw]=0;
	if(nw!=1&&v[nw].size()==1) {
		lf[nw][++sz[nw]]=nw;
		dp[nw][nw]=1;
		return;
	}
	for(int i=0;i<v[nw].size();i++) {
		int to=v[nw][i];
		if(to==fa) continue;
		dep[to]=dep[nw]+1;
		dfs(nw,to);
		sz1[nw]+=sz1[to];
		if(sz[nw]) {
			for(int j=1;j<=sz[nw];j++) {
				for(int k=1;k<=sz[to];k++) {
					int lx=lf[nw][j],ly=lf[to][k];
					long long tp=dp[nw][lx]*dp[to][ly]%mod*inv[dep[lx]+dep[ly]-(dep[nw]<<1)]%mod;
					tmp[lx]=(tmp[lx]+tp*(dep[lx]-dep[nw]))%mod;
					tmp[ly]=(tmp[ly]+tp*(dep[ly]-dep[nw]))%mod;
				}
			}
		} else {
			for(int j=1;j<=sz[to];j++) tmp[lf[to][j]]=dp[to][lf[to][j]];
		}
		for(int j=1;j<=sz[to];j++) lf[nw][++sz[nw]]=lf[to][j];
		for(int j=1;j<=sz[nw];j++) {
			dp[nw][lf[nw][j]]=tmp[lf[nw][j]];
			tmp[lf[nw][j]]=0;
		}
	} 
	for(int i=0;i<v[nw].size();i++) {
		int to=v[nw][i];
		if(to==fa) continue;
		long long s=0;
		for(int j=1;j<=sz[to];j++) s+=dp[nw][lf[to][j]];
		ans=(ans+(1+mod-s%mod)*sz1[to])%mod;
	}
} 
int main() {
	freopen("recollector.in","r",stdin); 
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=n;i++) inv[i]=qpow(i,mod-2);
	scanf("%d%d",&tc,&t);
	while(t--) {
		scanf("%d",&n);
		for(int i=1;i<n;i++) {
			int x,y;
			scanf("%d%d",&x,&y);
			v[x].emplace_back(y);
			v[y].emplace_back(x);
		}
		if(n==1) {
			printf("0\n");
			continue;
		}
		dfs(0,1);
		printf("%lld\n",ans);
		for(int i=1;i<=n;i++) {
			for(int j=1;j<=n;j++) printf("%d %d %lld?\n",i,j,dp[i][j]);
		}
		for(int i=1;i<=n;i++) v[i].clear();
		ans=0;
	}
	return 0;
}
//ÓÎ¼Ç£ºhttps://www.luogu.com.cn/article/1f0mcsi5
//start writing at 11:53
//wrong way...8 pts
