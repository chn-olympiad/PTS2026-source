#include<bits/stdc++.h>
using namespace std;
int T,n;
vector<int> v[5010];
long long P[5010][5010],dep[5010],mdep[5010];
int siz[5010];
const int mod=998244353;
long long qpow(long long x,int y){
	long long ans=1;
	while(y){
		if(y&1) ans=(ans*x)%mod;
		x=(x*x)%mod;
		y>>=1;
	}
	return ans;
}
long long ans;
int dp[5010][5010];
long long inv[5010];
void dfs(int u,int fa){
	siz[u]=1;
	dep[u]=dep[fa]+1;
	mdep[u]=dep[u];
	if(v[u].size()==1&&fa){
		P[u][1]=1;
		return;
	}
	for(auto i:v[u]){
		if(i!=fa){
			dfs(i,u);
			siz[u]+=siz[i];
			mdep[u]=max(mdep[u],mdep[i]);
		}
	}
	for(auto i:v[u]){
		if(i==fa) continue;
		for(int j=0;j<siz[u];j++) dp[u][j]=0;
		dp[u][0]=1;
		for(auto j:v[u]){
			if(i==j||j==fa) continue;
			for(int k=siz[u]-(mdep[i]-dep[i]+1)-1;k>=0;k--){
				dp[u][k]=0;
				for(int p=min(k,siz[j]);p>=1;p--) dp[u][k]=(dp[u][k]+P[j][p]*dp[u][k-p])%mod;
			}
		}
		long long now=0;
		for(int j=0;j<siz[u]-siz[i];j++){
			for(int k=1;k<=(mdep[i]-dep[i]+1);k++){
				P[u][k+1]=(P[u][k+1]+dp[u][j]*P[i][k]%mod*inv[j+k]%mod*k)%mod;
				now=(now+dp[u][j]*P[i][k]%mod*inv[j+k]%mod*k)%mod;
			}
		}
		ans=(ans+(1-now+mod)*siz[i])%mod;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>T>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++) v[i].clear();
		for(int i=1;i<=n;i++)
			for(int j=0;j<=n;j++) P[i][j]=0,dp[i][j]=0;
		for(int i=1;i<=n;i++) inv[i]=qpow(i,mod-2);
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			v[x].emplace_back(y),v[y].emplace_back(x);
		}
		ans=0;
		dfs(1,0);
		cout<<ans<<'\n';
	}
}
