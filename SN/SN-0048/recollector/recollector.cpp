#include<bits/stdc++.h>
#define int long long
using namespace std;

const int maxn=5055,mod=998244353;
int _,T,n,ans,dp[maxn][maxn],f[maxn][maxn],mxd[maxn],st[maxn],siz[maxn];
int F[maxn][maxn];
int k[maxn],tp;
vector<int> g[maxn];
int qpow(int x,int y){
	int res=1;
	while(y){
		if(y&1) res=res*x%mod;
		x=x*x%mod,y>>=1;
	}
	return res;
}
void dfss(int x,int u){
	if(x>tp){
		int sum=0,ppp=1,S=0;
		for(int i=1;i<=tp;i++){
			sum+=k[i],(ppp*=dp[st[i]][k[i]])%=mod;
			S+=siz[st[i]];
		}
		for(int i=1;i<=tp;i++){
			int P=k[i]*qpow(sum,mod-2)%mod*ppp%mod,res=0;
			for(int j=1;j<=tp;j++) (res+=F[st[j]][k[j]])%=mod;
			(f[u][k[i]+1]+=P*res%mod+P*(S-siz[st[i]]+mod)%mod)%=mod;
			(dp[u][k[i]+1]+=P)%=mod;
		}
		return;
	}
	for(int i=1;i<=mxd[st[x]];i++){
		k[x]=i;
		dfss(x+1,u);
	}
	for(int i=1;i<=mxd[u];i++){
		F[u][i]=f[u][i]*qpow(dp[u][i],mod-2)%mod;
	}
}
void dfs(int u,int fth){
	siz[u]=1;
	if(g[u].empty()||(fth&&(int)g[u].size()==1)){
		dp[u][1]=1;
		mxd[u]=1;
		return;
	}
	for(int v:g[u]){
		if(v==fth) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		mxd[u]=max(mxd[u],mxd[v]+1);
	}
	tp=0;
	for(int v:g[u]) if(v!=fth) st[++tp]=v;
	dfss(1,u);
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>_>>T;
	while(T--){
		cin>>n,ans=0;
		for(int i=1,x,y;i<n;i++){
			cin>>x>>y;
			g[x].push_back(y);
			g[y].push_back(x);
		}
		dfs(1,0);
		for(int i=1;i<=mxd[1];i++) (ans+=f[1][i])%=mod;
		cout<<ans<<'\n';
		for(int i=1;i<=n;i++){
			g[i].clear();
			for(int j=1;j<=n;j++) dp[i][j]=f[i][j]=0;
		}
	}
	return 0;
}
