#include<bits/stdc++.h>
using namespace std;
#define MAXN 5005
#define int long long 
const int mod =998244353;
inline int read(){
	int k=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){k=k*10+c-'0';c=getchar();}
	return k*f;
}
inline void write(int x){
	if(x<0)putchar('-');
	if(x<=9){putchar(x+'0');}
	else{write(x/10);putchar(x%10+'0');}
}
int T;
int n,k;
vector<int>a[MAXN];
int u,v;
int dp[MAXN][MAXN],inv[MAXN];
int fa[MAXN],dep[MAXN],md[MAXN],sz[MAXN];
inline int qpow(int x,int p){
	int ans=1;
	for(;p;p>>=1,x=x*x%mod){
		if(p&1){
			ans=ans*x%mod;
		}
	}
	return ans;
}
inline void dfs(int u,int f){
	fa[u]=f;
	dep[u]=dep[f]+1;
	md[u]=dep[u];
	for(int i=0;i<(int)a[u].size();i++){
		int v=a[u][i];
		if(v==f)continue;
		dfs(v,u);
		md[u]=max(md[u],md[v]);
	}
}
inline void dfs2(int u){
	int f=fa[u];
	for(int i=0;i<(int)a[u].size();i++){
		int v=a[u][i];
		if(v==f)continue;
		for(int i=0;i<=n;i++){
			dp[v][i]=inv[u]*md[v]%mod*dp[u][i]%mod;
			if(i>0)dp[v][i]=(dp[v][i]+inv[u]*(sz[u]-md[v])%mod*dp[u][i-1]%mod)%mod;
		}
		dfs2(v);
	}
}
inline void solve(){
	n=read();
	for(int i=1;i<=n;i++){
		a[i].clear();
	}
	for(int i=1;i<n;i++){
		u=read();v=read();
		a[u].push_back(v);
		a[v].push_back(u);
	}
	dfs(1,0);
	for(int i=1;i<=n;i++){
		md[i]=md[i]-dep[i]+1;
	}
	for(int i=1;i<=n;i++){
		int ans=0;
		for(int j=0;j<(int)a[i].size();j++){
			int v=a[i][j];
			if(v==fa[i])continue;
			ans+=md[v];
		}
		sz[i]=ans;
		inv[i]=qpow(ans,mod-2);
		//cout<<sz[i]<<" "<<inv[i]<<endl;
	}
	dp[1][0]=1;
	dfs2(1);
	int ans=0;
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			ans+=dp[i][j]*j%mod;
			ans%=mod;
		}
	}
	write(ans);
	putchar('\n');
	return ;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	T=read();T=read();
	while(T--){
		solve();
	}
	return 0;
}

