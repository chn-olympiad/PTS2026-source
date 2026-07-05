#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
const int N = 5005,mod = 998244353;
int qwq,n,u,v,dp[N][N],siz[N],inv[N],len[N],son[N],pre[N][N],suf[N][N],tmp[N],dp3[N],tmp2[N],lst[N],spre[N],ssuf[N],cnt,sum,ans;
vector<int> g[N];
void dfs(int u,int fa){
	siz[u] = 1,len[u] = son[u] = 0;
	for(auto v : g[u]){
		if(v == fa)continue;
		dfs(v,u);
		siz[u] += siz[v];
		if(len[son[u]] < len[v])son[u] = v;
	}
	len[u] = len[son[u]] + 1;
	if(g[u].size() == 1){
		dp[u][1] = 1;
		return;
	}
	cnt = sum = 0;
	for(int i = 0;i <= n;i++)pre[0][i] = dp[son[u]][i];
	spre[0] = len[son[u]];
	memset(dp3,0,sizeof(dp3));
	dp3[0] = 1;
	for(auto v : g[u]){
		if(v == fa || v == son[u])continue;
		lst[++cnt] = v;
		spre[cnt] = spre[cnt - 1] + len[v];
		sum += len[v];
		for(int i = 0;i <= n;i++)tmp[i] = tmp2[i] = 0;
		for(int i = n;i >= 0;i--){
			for(int j = 1;j <= len[v] && j <= i;j++){
				tmp[i] = (tmp[i] + 1ll * pre[cnt - 1][i - j] * dp[v][j]) % mod;
				tmp2[i] = (tmp2[i] + 1ll * dp3[i - j] * dp[v][j]) % mod;
			}
		}
		for(int i = 0;i <= n;i++)pre[cnt][i] = tmp[i],dp3[i] = tmp2[i];
	}
	memset(suf[cnt + 1],0,sizeof(suf[cnt + 1]));
	ssuf[cnt + 1] = 0,suf[cnt + 1][0] = 1;
	for(int i = cnt;i >= 1;i--){
		ssuf[i] = ssuf[i + 1] + len[lst[i]];
		memset(tmp,0,sizeof(tmp));
		for(int j = n;j >= 0;j--){
			for(int k = 1;k <= len[lst[i]] && k <= j;k++){
				tmp[j] = (tmp[j] + 1ll * suf[i + 1][j - k] * dp[lst[i]][k]) % mod;
			}
		}
		memcpy(suf[i],tmp,sizeof(suf[i]));
	}
	for(int i = 1;i <= cnt;i++){
		memset(tmp,0,sizeof(tmp));
		for(int j = 0;j <= spre[i - 1];j++){
			for(int k = 0;k <= ssuf[i + 1];k++){
				tmp[j + k] = (tmp[j + k] + 1ll * pre[i - 1][j] * suf[i + 1][k]) % mod;
			}
		}
		int val = 0;
		for(int j = 1;j <= len[lst[i]];j++){
			for(int k = 0;k <= n;k++){
				int p = 1ll * dp[lst[i]][j] * inv[j + k] % mod * j % mod * tmp[k] % mod;
				dp[u][j + 1] = (dp[u][j + 1] + p) % mod;
				val = (val + p) % mod;
			}
		}
		ans = (ans + 1ll * (mod + 1 - val) * siz[lst[i]]) % mod;
	}
	int val = 0;
	for(int i = 1;i <= len[son[u]];i++){
		for(int j = 0;j <= sum;j++){
			int p = 1ll * dp[son[u]][i] * inv[i + j] % mod * i % mod * dp3[j] % mod;
			dp[u][i + 1] = (dp[u][i + 1] + p) % mod;
			val = (val + p) % mod;
		}
	}
	ans = (ans + 1ll * (mod + 1 - val) * siz[son[u]]) % mod;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin >> qwq >> qwq;
	while(qwq--){
		cin >> n;
		for(int i = 1;i <= n;i++)g[i].clear();
		for(int i = 1;i <= n;i++)memset(dp[i],0,sizeof(dp[i]));
		ans = 0;
		inv[1] = 1;
		for(int i = 2;i <= n;i++)inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
		for(int i = 1;i < n;i++){
			cin >> u >> v;
			g[u].push_back(v),g[v].push_back(u);
		}
		dfs(1,0);
		cout << ans << endl;
	}
}
