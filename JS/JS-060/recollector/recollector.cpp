#include<bits/stdc++.h>
using namespace std;
// #define int long long
const int N=5007,M=998244353;
using ll=long long;
int f[N][N],dp[N],inv[N],dp2[N],sz[N],n,ans;
vector<int> g[N];
int qpow(int a,int b){
	int ans=1;
	while (b){
		if (b&1) ans=(ll)ans*a%M;
		a=(ll)a*a%M,b>>=1;
	}
	return ans;
}
void dfs(int u,int fa){
	sz[u]=1;
	vector<int> son;son.clear();
	for (auto v:g[u]){
		if (v==fa) continue;
		dfs(v,u),son.push_back(v),sz[u]+=sz[v];
	}
	for (int i=0;i<=sz[u];++i)
		f[u][i]=dp[i]=0;
	if ((int)g[u].size()==1 && fa){
		f[u][1]=1;
		return ;
	}
	dp[0]=sz[u]=1;
	for (auto v:son){
		for (int i=0;i<=sz[u]+sz[v];++i)
			dp2[i]=0;
		for (int i=0;i<=sz[u];++i)
			for (int j=0;j<=sz[v];++j){
				dp2[i+j]+=(ll)dp[i]*f[v][j]%M;
				if (dp2[i+j]>=M) dp2[i+j]-=M;
			}
		for (int i=0;i<=sz[u]+sz[v];++i)
			dp[i]=dp2[i];
		sz[u]+=sz[v];
	}
	for (auto v:son){
		for (int i=0;i<=sz[u]-sz[v];++i)
			dp2[i]=0;
		int st=0;
		while (!f[v][st]) ++st;
		int iv=qpow(f[v][st],M-2);
		for (int i=0;i<=sz[u]-sz[v];++i){
			int x=dp[i+st];
			for (int j=st+1;j<=i+st && j<=sz[v];++j){
				x-=(ll)f[v][j]*dp2[i+st-j]%M;
				if (x<0) x+=M;
			}
			dp2[i]=(ll)x*iv%M;
			for (int j=0;j<=sz[v];++j){
				int p=(ll)f[v][j]*dp2[i]%M*inv[i+j]%M;
				ans+=(ll)p*i%M*sz[v]%M,f[u][j+1]+=(ll)p*j%M;
				if (ans>=M) ans-=M;
				if (f[u][j+1]>=M) f[u][j+1]-=M;
			}
		}
	}
}
int read(){
	int ans=0;
	char ch=getchar();
	while (ch<48 || ch>57) ch=getchar();
	while (ch>47 && ch<58) ans=(ans<<3)+(ans<<1)+(ch^48),ch=getchar();
	return ans;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[0]=inv[1]=1;
	for (int i=2;i<=5000;++i)
		inv[i]=(ll)inv[M%i]*(M-M/i)%M;
	int id=read(),T=read();
	while (T--){
		n=read(),ans=0;
		for (int i=1;i<=n;++i)
			g[i].clear();
		for (int i=1,u,v;i<n;++i){
			u=read(),v=read();
			g[u].push_back(v),g[v].push_back(u);
		}
		dfs(1,0);
		printf("%d\n",ans);
	}
	return 0;
}