
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=5e3+5,mod=998244353;
int n;
vector<int> a[MAXN];
int dep[MAXN],sz[MAXN],depth[MAXN];
int inv[MAXN];
int dp[MAXN][MAXN];
int f[2][MAXN];
int ans;
int pw(int x,int y){
	if(!y){
		return 1;
	}
	int t=pw(x,y/2);
	if(y&1){
		return t*t%mod*x%mod;
	}else{
		return t*t%mod;
	}
}
void dfs(int x,int p){
	dep[x]=sz[x]=1;
	depth[x]=1e18;
	vector<int> vec;
	for(int i=0;i<a[x].size();i++){
		int to=a[x][i];
		if(to==p){
			continue;
		}
		dfs(to,x);
		sz[x]+=sz[to];
		dep[x]=max(dep[x],dep[to]+1);
		depth[x]=min(depth[x],depth[to]+1);
		vec.push_back(to);
	}
	if(a[x].size()==1&&x!=1){
		dp[x][1]=1;
		depth[x]=1;
		return ;
	}
	for(int i=0;i<vec.size();i++){
		f[0][0]=1;
		int cur=1;
		int maxn=0,sum=0;
		for(int j=0;j<vec.size();j++){
			if(i==j){
				continue;
			}
			int to=vec[j];
			sum+=dep[to];
			for(int k=0;k<=sum;k++){
				f[cur][k]=0;
			}
			for(int k=0;k<=sum;k++){
				for(int l=depth[to];l<=dep[to]&&l<=k;l++){
					(f[cur][k]+=f[cur^1][k-l]*dp[to][l]%mod)%=mod;
				}
			}
			cur^=1;
		}
		cur^=1;
		int to=vec[i];
		for(int j=depth[to];j<=dep[to];j++){
			for(int k=0;k<=sum;k++){
				int now=dp[to][j]*f[cur][k]%mod*j%mod*inv[j+k]%mod;
				(dp[x][j+1]+=now)%=mod;
				// cout<<to<<" "<<now<<" "<<dp[to][j]<<" "<<f[cur][k]<<" "<<j<<" "<<k<<" "<<sz[to]<<" "<<dp[to][j]*f[cur][k]*(1-1.0*j/(j+k))<<"\n";
				(ans+=sz[to]*dp[to][j]%mod*f[cur][k]%mod*(1-j*inv[j+k]%mod)%mod)%=mod;
			}
		}
		for(int j=0;j<=sum;j++){
			f[0][j]=f[1][j]=0;
		}
	}
	// for(int i=0;i<=dep[x];i++){
	// 	cout<<x<<" "<<i<<" "<<dp[x][i]<<"\n";
	// }
}
void solve(){
	for(int i=1;i<=n;i++){
		a[i].clear();
		for(int j=1;j<=n;j++){
			dp[i][j]=0;
		}
	}
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		a[x].push_back(y);
		a[y].push_back(x);
	}
	ans=0;
	dfs(1,0);
	cout<<(ans+mod)%mod<<"\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<MAXN;i++){
		inv[i]=pw(i,mod-2);
	}
	int t;
	cin>>t>>t;
	while(t--){
		solve();
	}
	return 0;
}