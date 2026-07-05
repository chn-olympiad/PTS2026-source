#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N=5005,mod=998244353;
int inv[N];

int ksm(int x,int y){
	int res=1;
	while(y){
		if(y&1) (res*=x)%=mod;
		(x*=x)%=mod;
		y>>=1;
	}
	return res;
}

int n,dp[N][N],siz[N],res,mde[N];
vector<int> e[N];
int c[N],g[N];

void dfs(int x,int fa){
	mde[x]=0;
	if(e[x].size()==1&&x!=1){
		siz[x]=1;mde[x]=1;
		dp[x][1]=1;
		return;
	}
	for(int i:e[x]){
		if(i==fa) continue;
		dfs(i,x);
		mde[x]=max(mde[x],mde[i]+1);
	}
	for(int j=1;j<=n;j++) c[j]=0;
	siz[x]=1;c[0]=1;
	for(int i:e[x]){
		if(i==fa) continue;
		fill(g,g+n+1,0);
		for(int j=siz[x];j>=0;j--){
			for(int k=mde[i];k>=1;k--){
				(g[j+k]+=c[j]*dp[i][k]%mod)%=mod;
			}
		}
		siz[x]+=siz[i];
		for(int j=0;j<=siz[x];j++) c[j]=g[j];
	}
	for(int i:e[x]){
		if(i==fa) continue;
		fill(g,g+n+1,0);
		for(int j=siz[x];j>=mde[i];j--){
			int num=c[j];
			for(int k=0;k<=mde[i];k++){
				if(j-k>siz[x]-mde[i]) continue;
				if(k==mde[i]) g[j-k]=num*ksm(dp[i][k],mod-2)%mod;
				else (num-=g[j-k]*dp[i][k])%=mod;
			}
		}
		int is=0;
		for(int j=siz[x]-siz[i];j>=0;j--){
			for(int k=siz[i];k>=0;k--){
				(is+=inv[j+k]*g[j]%mod*k%mod*dp[i][k]%mod)%=mod;
			}
		}
		(res+=(1+mod-is)*siz[i]%mod)%=mod;
		for(int j=siz[x]-siz[i];j>=0;j--){
			for(int k=siz[i];k>=0;k--){
				(dp[x][k+1]+=inv[j+k]*g[j]%mod*k%mod*dp[i][k]%mod)%=mod;
			}
		}
	}
}

void solve(){
	cin>>n;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) dp[i][j]=0;
	res=0;
	dfs(1,0);
	cout<<res<<endl;
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	inv[1]=1;
	for(int i=2;i<=N-5;i++) inv[i]=ksm(i,mod-2);
	ios::sync_with_stdio(0),cin.tie(0);
	int _,T;cin>>_>>T;while(T--) solve();
	return 0;
}
//rp++