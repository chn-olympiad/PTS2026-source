#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn = 5e2 + 5;
const int mod = 998244353;
int a[maxn];
vector<int> p[maxn];
int dp[maxn][maxn];
int dp1[maxn][maxn];
int dp2[maxn][maxn];
int dp3[maxn][maxn];
int dp4[maxn];
int dp5[maxn];
int siz[maxn];
int siz1[maxn];
int ksm(int n,int m) {
	int ans = 1ll;
	while(m) {
		if(m & 1ll) ans = ans * n % mod;
		n = n * n % mod;
		m >>= 1ll;
	}
	return ans;
}
int ans[maxn];
int n;
void dfs(int u,int fa) {
	siz[u] = 1;
	if(p[u].size() == 1) {
		dp1[u][1] = 1;
		return ;
	}
	for(int i = 0;i < p[u].size();i++) {
		int v = p[u][i];
		if(v == fa) continue;
		dfs(v,u);
	}
	dp[u][0] = 1;
	for(int i = 1;i <= n;i++) dp[u][i] = 0;
	for(int i = 0;i < p[u].size();i++) {
		int v = p[u][i];
		if(v == fa) continue;
		for(int j = 0;j <= siz[u];j++) {
			dp2[v][j] = dp[u][j];
		}
		siz1[v] = siz[u];
		for(int j = 1;j <= siz[u] + siz[v];j++) {
			dp5[j] = 0;
		}
		for(int j = 0;j <= siz[u];j++) {
			for(int k = 1;k <= siz[v];k++) {
				dp5[j + k] = (dp5[j + k] + dp[u][j] * dp1[v][k] % mod) % mod;
			}
		}
		for(int j = 0;j <= siz[u] + siz[v];j++) {
			dp[u][j] = dp5[j];
			//cout<<u<<' '<<j<<' '<<dp[u][j]<<endl;
		}
		siz[u] += siz[v];
	}
	//cout<<u<<' '<<dp[u][1]<<endl;
	siz[u] = 1;
	dp[u][0] = 1;
	for(int i = 1;i <= n;i++) dp[u][i] = 0;
	for(int i = p[u].size() - 1;i >= 0;i--) {
		int v = p[u][i];
		if(v == fa) continue;
		for(int j = 0;j <= siz[u];j++) {
			dp3[v][j] = dp[u][j];
		}
		for(int j = 1;j <= siz[u] + siz[v];j++) {
			dp5[j] = 0;
		}
		for(int j = 0;j <= siz[u];j++) {
			for(int k = 1;k <= siz[v];k++) {
				dp5[j + k] = (dp5[j + k] + dp[u][j] * dp1[v][k] % mod) % mod;
			}
		}
		for(int j = 0;j <= siz[u] + siz[v];j++) {
			dp[u][j] = dp5[j];
			//cout<<u<<' '<<dp[u][j]<<' '<<v<<endl;
		}
		siz[u] += siz[v];
	}
	for(int i = 0;i < p[u].size();i++) {
		int v = p[u][i];
		if(v == fa) continue;
		dp4[0] = 0;
		for(int j = 0;j <= siz1[v];j++) {
			for(int k = 0;k <= siz[u] - siz1[v] - siz[v];k++) {
				dp4[j + k] = (dp4[j + k] + dp2[v][j] * dp3[v][k] % mod) % mod;
			}
		}
		for(int j = 0;j <= siz[u] - siz[v];j++) {
			//cout<<v<<' '<<dp4[j]<<' '<<j<<endl;
			for(int k = 0;k <= siz[v];k++) {
				ans[v] = (ans[v] + dp4[j] * dp1[v][k] % mod * k % mod * ksm(j + k,mod - 2) % mod) % mod;
				//cout<<dp4[j] * dp1[v][k] % mod * k % mod * ksm(j + k,mod - 2) % mod<<' '<<v<<' '<<j<<' '<<k<<endl;
				dp1[u][k + 1] = (dp1[u][k + 1] + dp4[j] * dp1[v][k] % mod * k % mod * ksm(j + k,mod - 2) % mod) % mod;
			}
			dp4[j] = 0;
		}
	}
//	if(u == 5) {
//		cout<<dp1[u][1]<<endl;
//	}
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--) {
		memset(dp,0,sizeof(dp));
		memset(dp1,0,sizeof(dp1));
		memset(dp2,0,sizeof(dp2));
		memset(dp3,0,sizeof(dp3));
		memset(siz,0,sizeof(siz));
		memset(siz1,0,sizeof(siz1));
		memset(dp4,0,sizeof(dp4));
		memset(dp5,0,sizeof(dp5));
		memset(ans,0,sizeof(ans));
		cin>>n;
		int x,y;
		for(int i = 1;i < n;i++) {
			cin>>x>>y;
			p[x].push_back(y);
			p[y].push_back(x);
		}
		dfs(1,0);
		int ans1 = 0;
		for(int i = 2;i <= n;i++) {
			//cout<<ans[i] % mod<<endl;
			ans1 = (ans1 + (1 + mod - ans[i]) * siz[i] % mod) % mod;
		}
		cout<<ans1<<endl;
		for(int i = 1;i <= n;i++) {
			p[i].clear();
		}
	}
	return 0;
}
