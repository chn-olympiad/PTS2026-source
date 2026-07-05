#include<bits/stdc++.h>//code by MoCaRabbit 
using namespace std;
#define int long long 
bool bg=0;
const int mod=998244353;
int C,n;
vector<int>e[5010],NZ[5010];//设 ppp[x][i] 为 x 选择第 i 个儿子的概率 
int dp[5010][5010];//设 dp[x][l] 为 x 重链长度为 l 的概率 
int f[5010][5010],g[5010];//背包 dp 数组 
int inv[5010],siz[5010],ppp[5010],F[5010][5010],mg[5010],L[5010];
inline int power(int x,int y){
	if(y==0) return 1;
	int tot=power(x,y>>1);
	if(y&1) return tot*tot%mod*x%mod;
	else return tot*tot%mod;
}
int ans=0;
inline void dfs(int x,int fa,int dep){//进行一个 dp 的进行 
	ans+=dep;
//	cout<<x<<" "<<ans<<" "<<e[x].size()<<"\n";
	for(int i=0;i<=n;i++) f[x][i]=F[x][i]=dp[x][i]=0;
	siz[x]=1,f[x][0]=1;
	if(e[x].size()==1 && fa){
		dp[x][1]=1;
		NZ[x].push_back(1);
		return;
	}
	vector<int>nz;
	nz.push_back(0);
	for(int i=0;i<e[x].size();i++){
		if(e[x][i]==fa) continue;
//		cout<<e[x][i]<<"\n";
		dfs(e[x][i],x,dep+1);
		siz[x]+=siz[e[x][i]];
		for(int j=0;j<=siz[x];j++) g[j]=0,F[e[x][i]][j]=f[x][j];
		for(int J=nz.size()-1;J>=0;J--){//对重链长度之和进行一个超级无敌爆炸的神操作 
			int j=nz[J];
			for(int K=NZ[e[x][i]].size()-1;K>=0;K--){
				int k=NZ[e[x][i]][K];
				if(j+k<=siz[x]) g[j+k]=(g[j+k]+f[x][j]*dp[e[x][i]][k])%mod;
			} 
		}
		nz.clear();
		for(int j=0;j<=siz[x];j++){
			f[x][j]=g[j];
			if(f[x][j]) nz.push_back(j);
		}
	}//j-siz[x]+siz[e[x][i]]>=k 
	int SZ=siz[x];
	for(int i=0;i<=n;i++) f[x][i]=dp[x][i]=0;
	siz[x]=1,f[x][0]=1; 
	nz.clear();
	nz.push_back(0);
	for(int i=e[x].size()-1;i>=0;i--){
		if(e[x][i]==fa) continue;
		siz[x]+=siz[e[x][i]];
		
//		cout<<NZ[e[x][i]].size()<<" ???\n";
		//Count your answer
//		for(int j=0;j<=n;j++) mg[j]=0;
//		for(int j=0;j<=n;j++){
//			for(int k=0;j+k<=n;k++){
//				mg[j+k]=(mg[j+k]+F[e[x][i]][j]*f[x][k]%mod)%mod;
//			}
//		}
//		for(int j=1;j<=SZ;j++){
//			for(int k=1;k<=min(j,siz[e[x][i]]);k++){
//				dp[x][k+1]=(dp[x][k+1]+mg[j-k]*dp[e[x][i]][k]%mod*k%mod*inv[j]%mod)%mod;
//				ans=(ans-siz[e[x][i]]*mg[j-k]%mod*dp[e[x][i]][k]%mod*k%mod*inv[j]%mod+mod)%mod;
//				
////				ppp[e[x][i]]=(ppp[e[x][i]]+mg[j-k]*dp[e[x][i]][k]%mod*k%mod*inv[j]%mod)%mod;
////				cout<<x<<" "<<e[x][i]<<" "<<f[x][j]<<" "<<k<<" "<<inv[j]<<" "<<j<<"\n";
//			}
//		}

		vector<int>gm,mc,lq;
		for(int j=0;j<=n;j++) if(F[e[x][i]][j]) gm.push_back(j);
		for(int j=0;j<=n;j++) if(f[x][j]) mc.push_back(j);
		for(int j=0;j<=n;j++) mg[j]=0;
		for(int J=0;J<gm.size();J++){
			int j=gm[J];
			for(int K=0;K<mc.size();K++){
				int k=mc[K];
				if(j+k<=SZ) mg[j+k]=(mg[j+k]+F[e[x][i]][j]*f[x][k])%mod;
			}
		}
		for(int j=0;j<=n;j++) if(mg[j]) lq.push_back(j);
		for(int T=0;T<lq.size();T++){
			int t=lq[T];
			for(int K=0;K<NZ[e[x][i]].size();K++){
				int k=NZ[e[x][i]][K];
				int j=t+k;
				if(j<k) continue;
				dp[x][k+1]=(dp[x][k+1]+k*mg[j-k]%mod*dp[e[x][i]][k]%mod*inv[j])%mod;
				ans=(ans-siz[e[x][i]]*k*mg[j-k]%mod*dp[e[x][i]][k]%mod*inv[j])%mod;
				
//				ppp[e[x][i]]=(ppp[e[x][i]]+mg[j-k]*dp[e[x][i]][k]%mod*k%mod*inv[j]%mod)%mod;
//				cout<<x<<" "<<e[x][i]<<" "<<mg[j-k]<<" "<<dp[e[x][i]][k]<<" "<<k<<" "<<inv[j]<<" "<<j<<"\n";
			}
		}
		
		for(int j=0;j<=siz[x];j++) g[j]=0;
		for(int J=nz.size()-1;J>=0;J--){//对重链长度之和进行一个超级无敌爆炸的神操作 
			int j=nz[J];
			for(int K=NZ[e[x][i]].size()-1;K>=0;K--){
				int k=NZ[e[x][i]][K];
				if(j+k<=siz[x]) g[j+k]=(g[j+k]+f[x][j]*dp[e[x][i]][k]%mod)%mod;
			} 
		}
		nz.clear();
		for(int j=0;j<=siz[x];j++){
			f[x][j]=g[j];
			if(f[x][j]) nz.push_back(j);
		}
	}//j-siz[x]+siz[e[x][i]]>=k 
	
	for(int i=0;i<=n;i++) if(dp[x][i]) NZ[x].push_back(i); 
	
//	for(int i=0;i<e[x].size();i++){
//		if(e[x][i]==fa) continue;
//		for(int j=1;j<=siz[x];j++){
//			for(int k=1;k<=siz[e[x][i]];k++){
//				dp[x][k+1]=(dp[x][k+1]+f[x][j]*dp[e[x][i]][k]%mod*k%mod*inv[j]%mod)%mod;
//				ppp[x][i]=(ppp[x][i]+f[x][j]*dp[e[x][i]][k]%mod*k%mod*inv[j]%mod)%mod;
////				cout<<x<<" "<<e[x][i]<<" "<<f[x][j]<<" "<<k<<" "<<inv[j]<<" "<<j<<"\n";
//			}
//		}
//	}
}
//inline void dfs2(int x,int fa,int P,int d){
//	cout<<x<<" "<<P<<" "<<d<<"\n";
//	ans=(ans+P*d%mod)%mod;
//	int sum=0; 
//	for(int i=0;i<e[x].size();i++){
//		if(e[x][i]==fa) continue;
////		cout<<x<<" "<<e[x][i]<<" "<<ppp[x][i]<<"\n";
//		dfs2(e[x][i],x,P*(mod+1-ppp[e[x][i]])%mod,d+1);
//		sum=(sum+ppp[e[x][i]])%mod;
//	}
//	cout<<x<<" "<<sum<<"\n";
//}
inline void solve(){
//	cout<<clock()<<"\n";
	cin>>n;
	for(int i=1;i<=n;i++) L[i]=0,NZ[i].clear(),e[i].clear(),ppp[i]=0,inv[i]=power(i,mod-2);
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v),e[v].push_back(u);
	}
	ans=0;
	dfs(1,0,0);
	cout<<(ans%mod+mod)%mod<<"\n";
}
bool ed=0;
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	cout<<"\n"; 
	int t;
	cin>>C>>t;
	while(t--) solve();
//	cerr<<clock()<<" "<<(&ed-&bg)/1024.0<<" clk\n";
	return 0;
} 
//I need D，要打翻盘局 
//我旁边是 jmr，膜拜 jmr 
//我好像做出来了，代码感觉比较好写的样子，写写 
//Believe in myself!
//代码好写个锤子 
//好像三次方打出来了，第一步赢了 
//LBY NB!!!