#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353;
const int N=5010;
int n,c,t;
ll dp[N][N],g[N],tmp[N],siz[N],inv[N],ans;
vector<int> e[N];
ll ksm(ll x,ll k){
	ll res=1;
	while(k){
		if(k&1) res=res*x%mod;
		x=x*x%mod; k>>=1; 
	}
	return res;
}
void dfs(int x,int fa){
	siz[x]=1; int cnt=0; 
	for(int v:e[x]){
		if(v==fa) continue;
		dfs(v,x); cnt++;
	}
	for(int i=1;i<=n;i++) dp[x][i]=0;
	if(cnt==0){
		dp[x][1]=1; return;
	}
	for(int u:e[x]){
		if(u==fa) continue;
		for(int i=0;i<=n;i++) g[i]=0;
		siz[x]=0; g[0]=1;
		for(int v:e[x]){
			if(v==fa||v==u) continue;
			for(int j=1;j<=siz[v];j++){
				if(dp[v][j]==0) continue;
				for(int i=0;i<=siz[x];i++) tmp[i+j]=(tmp[i+j]+g[i]*dp[v][j]%mod)%mod;
			}
			siz[x]+=siz[v];
			for(int i=0;i<=siz[x];i++) g[i]=tmp[i],tmp[i]=0; 
		}	
		for(int i=1;i<=siz[u];i++){
			if(dp[u][i]==0) continue;
			for(int j=0;j<=siz[x];j++){
				ans=(ans+inv[i+j]*i%mod*g[j]%mod*dp[u][i]%mod*siz[x]%mod)%mod;
				dp[x][i+1]=(dp[x][i+1]+inv[i+j]*i%mod*g[j]%mod*dp[u][i]%mod)%mod;
			}
		}
		siz[x]+=siz[u]+1;
	}
}
void solve(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1;i<n;i++){
		int u,v; scanf("%d%d",&u,&v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
 	ans=0; dfs(1,0); cout<<ans<<'\n'; 
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=5000;i++) inv[i]=ksm(i,mod-2);
	scanf("%d%d",&c,&t);
	while(t--) solve();
	return 0;
}
