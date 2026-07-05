#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int T, n, dp[5005], f[5005][5005], dep[5005], t1[5005], t2[5005], anss, res[5005], inv[5005], ans[5005], val[5005];
vector <int> g[5005];
inline int fpow(int a, int b){
	int ans=1;
	while(b){
		if(b&1)ans=ans*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}
void dfs(int x, int fa){
	// cout<<x<<' '<<fa<<'\n';
	dep[x]=1;
	for(auto y:g[x])if(y!=fa){
		dfs(y,x);
		dep[x]=max(dep[x],dep[y]+1);
	}
	memset(dp,0,sizeof dp);
	int s=0;
	dp[0]=1;
	if(dep[x]==1){
		f[x][1]=1;
		return;
	}
	for(auto y:g[x])if(y!=fa){
		int sum=0;
		memset(t1,0,sizeof t1);
		for(int i=0; i<=s; i++){
			for(int j=0; j<=dep[y]; j++)if(f[y][j]){
				t1[i+j]=(t1[i+j]+dp[i]*f[y][j])%mod;
			}
		}
		memcpy(dp,t1,sizeof t1);
		s+=dep[y];
	}
	memcpy(t2,dp,sizeof t2);
	for(auto y:g[x])if(y!=fa){
		memset(t1,0,sizeof t1);
		int I=fpow(f[y][dep[y]],mod-2);
		for(int i=s; i>=dep[y]; i--){
			int t=dp[i]*I%mod;
			t1[i-dep[y]]=(t1[i-dep[y]]+t)%mod;
			for(int j=dep[y]; j>=0; j--)if(f[y][j]){
				dp[i-dep[y]+j]=(dp[i-dep[y]+j]-t*f[y][j])%mod;
			}
		}
		for(int i=0; i<=s; i++)t1[i]=(t1[i]%mod+mod)%mod;
		// memcpy(dp,t1,sizeof t1);
		for(int j=0; j<=dep[y]; j++)if(f[y][j]){
			for(int k=0; k<=s; k++)if(t1[k]){
				int p=f[y][j]*j%mod*inv[j+k]%mod*t1[k]%mod;
				ans[y]+=p;
				f[x][j+1]+=p;
				// ans[y]=(ans[y]+p)%mod;
				// f[x][j+1]=(f[x][j+1]+p)%mod;
			}
		}
		memcpy(dp,t2,sizeof t2);
	}
	for(int i=0; i<=dep[x]; i++)f[x][i]%=mod;
	for(auto y:g[x])if(y!=fa)ans[y]=(mod+1-ans[y]%mod)%mod;
}
void dfs2(int x, int fa){
	anss=(anss+res[x])%mod;
	for(auto y:g[x])if(y!=fa){
		res[y]=(res[x]+ans[y])%mod;
		dfs2(y,x);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1; i<=5000; i++)inv[i]=fpow(i,mod-2);
	cin>>T>>T;
	// cout<<T<<endl;
	while(T--){
		cin>>n;
		for(int i=0; i<=n; i++)val[i]=1;
		for(int i=0; i<=n; i++)g[i].clear();
		anss=0;
		memset(res,0,sizeof res);
		memset(dep,0,sizeof dep);
		memset(ans,0,sizeof ans);
		memset(dp,0,sizeof dp);
		memset(f,0,sizeof f);
		for(int i=1; i<n; i++){
			int u, v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		dfs2(1,0);
		cout<<anss<<'\n';
	}
	return 0;
}