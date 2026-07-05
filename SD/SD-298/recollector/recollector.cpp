#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353ll,N=2510;
int quiq(int x,int p){
	int res=1;
	while(p){
		if(p&1)res=res*x%mod;
		x=x*x%mod;
		p>>=1;
	}return res;
}int dp[N][N],c[N][N],hol,t,n,re[N],cur[N],son[N],fin[N][N],ans;
vector<int> tp[N],vec[N];
void brt(int u,int pos,int now,int p){ 
	if(pos==(int)vec[u].size()){
		for(int i:vec[u]){
			dp[u][i]=(dp[u][i]+p*cur[i]%mod*re[now]%mod)%mod;
		}
		return;
	}int v=vec[u][pos];
	for(int i=1;i<=n;i++){
		if(!c[v][i])continue;
		cur[v]=i;
		brt(u,pos+1,now+i,p*c[v][i]%mod);
	}cur[v]=0;
} 
void dfs(int u){
	if(vec[u].empty()){c[u][1]=1;return;}
	for(int i:vec[u]){
		dfs(i);
	}brt(u,0,0,1ll);
	for(int i:vec[u]){
		for(int j=1;j<=n;j++){
			if(!c[i][j])continue;
			c[u][j+1]=(c[u][j+1]+dp[u][i]*c[i][j]%mod)%mod;
		}
	}
	return;
}void rum(int u,int fa){
	for(int i:tp[u]){
		if(i==fa)continue;
		rum(i,u);
		vec[u].push_back(i);
	}
	return;
}void calc(int u){
	for(int i:vec[u]){
		for(int j=0;j<=n;j++){
			if(j!=0)fin[i][j]=(fin[i][j]+fin[u][j-1]*((1-dp[u][i])%mod+mod)%mod)%mod;
			fin[i][j]=(fin[i][j]+fin[u][j]*dp[u][i]%mod)%mod;
		}calc(i);
	}
}
void solve(){
	ans=0;
	cin>>n;
	for(int i=1;i<=n;i++){
		vec[i].clear(),tp[i].clear();
		for(int j=0;j<=n;j++){
			c[i][j]=dp[i][j]=fin[i][j]=0;
		}
	}
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		tp[u].push_back(v);
		tp[v].push_back(u);
	}rum(1,0);
	dfs(1);
	fin[1][0]=1;
	calc(1);
	for(int i=2;i<=n;i++){
		for(int j=1;j<=n;j++){
			ans=(ans+fin[i][j]*j%mod)%mod;
		}
	}cout<<ans<<"\n";
}void pr(){
	for(int i=0;i<=2501;i++)re[i]=quiq(i,mod-2);
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	pr();
	cin>>hol>>t;
	while(t--){
		solve();
	}
	return 0;
}

