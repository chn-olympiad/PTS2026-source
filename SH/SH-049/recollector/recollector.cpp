#include<bits/stdc++.h>
using ll=long long;
int n,C;
const int maxn=1503;
const int mod=998244353;
std::vector<int> G[maxn];
ll dp[maxn][maxn],f[maxn][maxn],out[maxn][maxn],f2[maxn][maxn];
ll have[maxn];
int rdep[maxn];
ll inv[maxn];
void dfs(int u,int fa){
	for(int i=0;i<=n;i++) dp[u][i]=0;
//	for(int i=0;i<=n;i++) f[u][i]=f2[u][i]=out[u][i]=0;
	have[u]=1;
	if(n==1 or (u!=1 and G[u].size()==1)){
		rdep[u]=1;
		dp[u][1]=1;
		return;
	}
	rdep[u]=0;
	for(int v:G[u]){
		if(v==fa) continue;
		dfs(v,u);
		rdep[u]=std::max(rdep[u],rdep[v]+1);
	}
//	std::cout<<rdep[u]<<" "<<u<<"\n";
	f[0][0]=1;
	int lim=0;
	for(int i=1;i<=G[u].size();i++){
		int v=G[u][i-1];
		if(v==fa) {
			for(int dep=0;dep<=n;dep++){
				f[i][dep]=f[i-1][dep];
			}
			continue;
		}
		lim+=rdep[v];
		for(int dep=lim+1;dep<=n;dep++) f[i][dep]=0;
		for(int dep=0;dep<=lim;dep++){
			f[i][dep]=0;
			for(int now=1;now<=rdep[v];now++){
				f[i][dep]+=f[i-1][dep-now]*dp[v][now];
				f[i][dep]%=mod;
			}
		//	std::cout<<"f "<<i<<" "<<dep<<" "<<f[i][dep]<<"\n";
		}
	}
	int m=G[u].size();
	for(int i=0;i<=n;i++)f2[m+1][i]=0;
	f2[m+1][0]=1;
	lim=0;
	for(int i=m;i>=1;i--){
		int v=G[u][i-1];
		if(v==fa) {
			for(int dep=0;dep<=n;dep++){
				f2[i][dep]=f2[i+1][dep];
			}
			continue;
		}
		lim+=rdep[v];
		for(int dep=lim+1;dep<=n;dep++) f2[i][dep]=0;
		for(int dep=0;dep<=lim;dep++){
			f2[i][dep]=0;
			for(int now=1;now<=rdep[v];now++){
				f2[i][dep]+=f2[i+1][dep-now]*dp[v][now];
				f2[i][dep]%=mod;
			}
		}
	}
	//std::cout<<lim<<"\n";
	for(int i=1;i<=m;i++){
		int v=G[u][i-1];
		if(v==fa) continue;
		for(int dep=0;dep<=lim-rdep[v];dep++){
			out[v][dep]=0;
			for(int left=0;left<=dep;left++){
				out[v][dep]+=f[i-1][left]*f2[i+1][dep-left];
				out[v][dep]%=mod;
	//			if(f[i-1][left]*f2[i+1][dep-left]>0) std::cout<<left<<" "<<dep-left<<"yy\n";
			}
	//		std::cout<<"?"<<v<<" "<<dep<<" "<<out[v][dep]<<"\n";
		}
	}
	for(int dep=1;dep<=rdep[u];dep++){
		for(int v:G[u]){
			if(v==fa) continue;
			ll p=0;
			for(int j=0;j<=lim-rdep[v];j++){
				if(j+dep-1<=n)p+=out[v][j]*(dep-1)%mod*inv[j+dep-1];
		//		std::cout<<"??"<<out[v][j]<<" "<<dep<<" "<<inv[j+dep-1]<<"\n";
				p%=mod;
			}
		//	std::cout<<p<<" ";
			p=p*dp[v][dep-1]%mod;
	//		std::cout<<u<<" "<<v<<" "<<dep<<" "<<p<<"\n";
			have[v]=(have[v]-p)%mod;
			dp[u][dep]+=p; dp[u][dep]%=mod;
		}
	//	std::cout<<"!!"<<u<<" "<<dep<<" "<<dp[u][dep]<<"\n";
	}
}
int ans[maxn];
void dfs2(int u,int fa){
	for(int v:G[u]){
		if(v==fa) continue;
		ans[v]=(ans[u]+have[v])%mod;
	//	std::cout<<u<<" "<<v<<" "<<ans[u]<<" "<<have[v]<<"??\n";
		dfs2(v,u);
	}
}
void solve(){
	std::cin>>n;
	for(int i=1;i<=n;i++){
		G[i].clear();
	}
	for(int i=1;i<n;i++){
		int u,v; std::cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	dfs(1,0);
	dfs2(1,0);
	int totans=0;
	for(int i=1;i<=n;i++){
		totans=(totans+ans[i])%mod;
	}
//	std::cout<<"\n";
	std::cout<<(totans+mod)%mod<<"\n";
//	for(int i=1;i<=n;i++){
//		std::cout<<have[i]<<" ";
//	}
//	std::cout<<"\n";
//	for(int i=1;i<=n;i++){
//		std::cout<<dp[i][1]<<" ";
//	}
//	std::cout<<"\n";
//	std::cout<<9*inv(20)%mod;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T; std::cin>>C>>T;
	inv[1]=1;
	for(int i=2;i<maxn;i++){
		inv[i]=-inv[mod%i]*(mod/i)%mod;
	}
	while(T--) solve();
}
/*
0 1
18
16 13
3 6
9 1
2 1
12 1
11 4
7 17
8 6
8 12
2 4
11 17
14 15
5 6
10 7
7 13
13 14
18 8
*/
