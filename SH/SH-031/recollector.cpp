#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define N 5010
#define mod 998244353
int c,t,dp[N][N],sz[N],now[N],f[N],ex[N],n,fans,maxx;
vector<int> g[N];
inline int binpow(int a,int b){
	int ans=1;
	while(b){
		if(b&1){
			ans*=a;
			ans%=mod;
		}
		a*=a;
		a%=mod;
		b/=2;
	}
	return ans;
}
inline int inv(int x){
	return binpow(x,mod-2);
}
inline void dfs(int x,int from){
	sz[x]=1;
	for(auto v:g[x]){
		if(v!=from){
			dfs(v,x);
			sz[x]+=sz[v];
		}
	}
	dp[x][0]=1;
	if((g[x].size()==1)&&(x!=1)){
		dp[x][0]=0;
		dp[x][1]=1;
		return ;
	}
	int pre=0;
	for(auto v:g[x]){
		if(v!=from){
			for(int i=0;i<=pre+sz[v];i++){
				now[i]=0;
			}
			for(int i=0;i<=pre;i++){
				for(int j=1;j<=sz[v];j++){
					now[i+j]+=dp[x][i]*dp[v][j]%mod;
					now[i+j]-=(now[i+j]>=mod)*mod;
				}
			}
			for(int i=0;i<=pre+sz[v];i++){
				dp[x][i]=now[i];
			}
			pre+=sz[v];
		}
	}
	for(int i=0;i<=sz[x];i++){
		f[i]=0;
	}
	for(auto v:g[x]){
		if(v!=from){
			maxx=0;
			for(int i=1;i<=sz[v];i++){
				if(dp[v][i]!=0){
					maxx=i;
				}
			}
			for(int i=1;i<=sz[x];i++){
				now[i]=0;
			}
			int pp=inv(dp[v][maxx]);
			for(int i=sz[x]-sz[v]-1;i>=0;i--){
				now[i]=dp[x][i+maxx];
				for(int j=1;j<=maxx-1;j++){
					now[i]+=mod-now[i+maxx-j]*dp[v][j]%mod;
					now[i]-=(now[i]>=mod)*mod;
				}
				now[i]*=pp;
				now[i]%=mod;
			}
			int ans=0;
			for(int i=0;i<=sz[x]-sz[v]-1;i++){
				for(int j=1;j<=sz[v];j++){
					pre=now[i]*dp[v][j]%mod*j%mod*ex[i+j]%mod;
					ans+=pre;
					ans-=(ans>=mod)*mod;
					f[j+1]+=pre;
					f[j+1]-=(f[j+1]>=mod)*mod;
				}
			}
			fans+=(1+mod-ans)%mod*sz[v]%mod;
			fans-=(fans>=mod)*mod;
		}
	}
	for(int i=1;i<=sz[x];i++){
		dp[x][i]=f[i];
	}
	return ;
}
inline void solve(){
	fans=0;
	cin>>n;
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
		g[u].pb(v);
		g[v].pb(u);
	}
	dfs(1,0);
	for(int i=1;i<=n;i++){
		for(int j=0;j<=sz[i];j++){
			dp[i][j]=0;
		}	
		sz[i]=0;
		g[i].clear();
	}
	cout<<fans<<'\n';
	return ;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	for(int i=1;i<=5000;i++){
		ex[i]=inv(i);
	}
	cin>>c>>t;
	while(t--){
		solve();
	}
	return 0;
}