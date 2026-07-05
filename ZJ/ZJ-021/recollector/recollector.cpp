#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;
int ksm(int u,int v=mod-2){int t=1;while(v)t=1ll*t*((v&1)?u:1)%mod,u=1ll*u*u%mod,v>>=1;return t;}
int inv[5005];
int n;
vector<int>e[5005];
int dep[5005],sz[5005];
int dp[5005][5005];
int f[5005],g[5005];
int ans;
void dfs(int u,int fa){
	dep[u]=1,sz[u]=1;
	for(auto v:e[u]) if(v!=fa){
		dfs(v,u),dep[u]=max(dep[u],dep[v]+1),sz[u]+=sz[v];
	}
	for(int i=1;i<=dep[u];i++) dp[u][i]=0;
	if(dep[u]==1){
		dp[u][1]=1;
		return;
	}
	int cnt=0;f[0]=1;
	for(auto v:e[u]) if(v!=fa){
		for(int i=cnt+dep[v];i>=0;i--){
			f[i]=0;
			for(int j=min(cnt,i-1);j>=i-dep[v]&&j>=0;j--){
				f[i]=(f[i]+1ll*f[j]*dp[v][i-j])%mod;
			}
		}
		cnt+=dep[v];
	}
	for(auto v:e[u]) if(v!=fa){
		for(int i=cnt;i>=dep[v];i--){
			int tmp=f[i];
			for(int j=min(cnt-dep[v],i-1);j>i-dep[v];j--){
				tmp=(tmp-1ll*g[j]*dp[v][i-j])%mod;
			}
			tmp=(tmp+mod)%mod;
			g[i-dep[v]]=1ll*tmp*ksm(dp[v][dep[v]])%mod;
		}
		int p=0;
		for(int i=1;i<=dep[v];i++){
			for(int j=0;j<=cnt-dep[v];j++){
				ll tmp=1ll*g[j]*dp[v][i]%mod*inv[i+j]%mod*i;
				dp[u][i+1]=(dp[u][i+1]+tmp)%mod,p=(p+tmp)%mod;
			}
		}
		ans=(ans+1ll*(1-p)*sz[v]%mod+mod)%mod;
	}
}
void solve(){
	cin>>n,ans=0;
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=1,u,v;i<n;i++) cin>>u>>v,e[u].emplace_back(v),e[v].emplace_back(u);
	dfs(1,0);
	cout<<ans<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	inv[1]=1;
	for(int i=2;i<=5000;i++) inv[i]=mod-1ll*mod/i*inv[mod%i]%mod;
	int ID,Ca;cin>>ID>>Ca;while(Ca--)solve();
	// cerr<<clock()*1.0/CLOCKS_PER_SEC<<"\n";
	return 0;
}