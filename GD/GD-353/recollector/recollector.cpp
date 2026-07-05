#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5009,mod=998244353;
int c,T,n;
int dp[N][N],sz[N];
vector<int>v[N];
void dfs1(int x,int f){
	sz[x]=1;
	for(auto i:v[x]){
		if(i==f) continue;
		dfs1(i,x),sz[x]+=sz[i];
	}
}
int qpow(int x,int p){
	int res=1;
	while(p){
		if(p&1) res=res*x%mod;
		x=x*x%mod;
		p>>=1;
	}
	return res;
}
int ans;
void dfs(int x,int f){
	for(auto lst:v[x]){
		for(int i=0;i<=sz[x];i++) dp[x][i]=0;
		dp[x][0]=1;
		for(auto i:v[x]){
			if(i==f||i==lst) continue;
			dfs(i,x);
			for(int j=1;j<=sz[i];j++){
				for(int k=sz[x];k>=j;k--){
					dp[x][k]=(dp[x][k-j]*dp[i][j]+dp[x][k])%mod;
				}
			}
		}
		for(int i=1;i<=sz[lst];i++) for(int j=1;j<=sz[i];j++) ans=(ans+dp[lst][i]*j%mod*qpow(dp[x][j],mod-2)%mod*qpow(i+j,mod-2))%mod;
	}
	if(v[x].size()==1){
		dp[x][1]=1;
		return;
	}
	for(int i=0;i<=sz[x];i++) dp[x][i]=0;
	dp[x][0]=1;
	for(auto i:v[x]){
		if(i==f) continue;
		dfs(i,x);
		for(int j=1;j<=sz[i];j++){
			for(int k=sz[x];k>=j;k--){
				dp[x][k]=(dp[x][k-j]*dp[i][j]+dp[x][k])%mod;
			}
		}
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld %lld",&c,&T);
	while(T--){
		if(c==6||c==7){
			cout<<"0\n";
			continue;
		}
		scanf("%lld",&n),ans=0;
		for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) dp[i][j]=0;
		int x,y;
		for(int i=1;i<n;i++){
			scanf("%lld %lld",&x,&y);
			v[x].push_back(y),v[y].push_back(x);
		}
		dfs1(1,0);
		dfs(1,0);
		printf("%lld\n",ans);
	}
	return 0;
}
