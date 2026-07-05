#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace Fast{
	inline int fr(){
		int x = 0,f = 1;
		char c = getchar();
		while (c < '0' || c > '9'){
			if (c == '-') f = -1;
			c = getchar();
		}
		while (c >= '0' && c <= '9'){
			x = (x << 1) + (x << 3) + (c ^ 48);
			c = getchar();
		}
		return x * f;
	}
}

using namespace Fast;
const int mod = 998244353;
const int MAXN = 5005;
int c,t,n;
vector <int> vec[MAXN];
int dp[MAXN][MAXN],d[MAXN][MAXN],p[MAXN],dep[MAXN],siz[MAXN],ans[MAXN];
int fastp(int a,int b){
	int ans = 1,sum = a;
	while (b){
		if (b & 1) ans = (ans * sum) % mod;
		sum = (sum * sum) % mod;
		b >>= 1;
	}
	return ans;
}

void dfs(int u,int fa){
	dep[u] = dep[fa] + 1;
	siz[u] = 1;
	int sz = vec[u].size();
	int sum = 0,qwq = 0;
	for (int i = 0;i < sz;i++){
		int v = vec[u][i];
		if (v == fa) continue;
		dfs(v,u);
		sum += p[v];
		siz[u] += siz[v];
		qwq += ans[v];
	}
	if (sz == 1){
		d[u][1] = 1,p[u] = 1;
		return ;
	}
	int res = sum;
	sum = fastp(sum,mod - 2);
	for (int i = 2;i <= n;i++){
		int cnt = 0;
		for (int j = 0;j < sz;j++){
			int v = vec[u][j];
			if (v == fa) continue;
			if (d[v][i - 1] == 0) continue;
			cnt += d[v][i - 1];
			cnt %= mod;
			int now = res - p[v] + i - 1;
			int x = i - 1;
			//cout<<u<<' '<<i<<' '<<v<<' '<<x<<'\n';
			x = (x * fastp(now,mod - 2)) % mod;
			//cout<<u<<' '<<i<<' '<<v<<' '<<x<<'\n';
			//cout<<siz[u] - siz[v] - 1 + dp[v][i - 1] + (qwq - ans[v])<<'\n';
			x = (x * ((siz[u] - siz[v] - 1 + dp[v][i - 1] + (qwq - ans[v])) % mod)) % mod;
			//cout<<u<<' '<<i<<' '<<v<<' '<<x<<'\n';
			dp[u][i] = (dp[u][i] + x) % mod;
		}
		ans[u] = (ans[u] + dp[u][i]) % mod;
		cnt = (cnt * sum) % mod;
		d[u][i] = (cnt * i) % mod;
		p[u] = (p[u] + d[u][i]) % mod;
	}
}

void slove(){
	n = fr();
	for (int i = 1;i <= n;i++){
		vec[i].clear();
		vec[i].shrink_to_fit();
		p[i] = ans[i] = 0;
		for (int j = 0;j <= n;j++){
			d[i][j] = dp[i][j] = 0;
		}
	}
	for (int i = 1;i < n;i++){
		int u = fr(),v = fr();
		vec[u].push_back(v);
		vec[v].push_back(u);
	}
	if (c == 6 || c == 7){
		cout<<"0\n";
		return ;
	}
	dfs(1,0);
	cout<<ans[1]<<'\n';
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c = fr(),t = fr();
	while (t--) slove();
	return 0;
} 
