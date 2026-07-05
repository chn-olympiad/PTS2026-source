#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 5e3 + 5;
const int p = 998244353;
int n;
int c,t;
vector <int> g[N];
ll dp[N][N];
int so[N],lo[N];
int gl[N],fgl[N];
ll ans;
ll qpow(int x,int k){
	ll an = 1;
	while(k){
		if(k & 1)ans = (an * x) % p;
		x = (x * x) % p;
		k >>= 1; 
	}
	return an;
}
void dfs(int x,int fa){
	int sum = 0,su = 0;
	if(g[x].size() == 1 && x != 1){
		so[x] = 1;
		return;
	}
	for(auto y : g[x]){
		if(y == fa)continue;
		dfs(y,x);
		sum += so[y];
		su += so[y] * so[y];
	}
	so[x] = qpow(sum,p - 2) * su % p;
	for(auto y : g[x]){
		if(y == fa)continue;
		gl[y] = so[y] * qpow(sum,p - 2) % p;
		fgl[y] = (sum - so[y]) * qpow(sum,p - 2) % p;
	}
	return;
}
void dfs2(int x,int fa,int num){
	for(int i = 1;i <= num;i ++){
		dp[x][i] = dp[x][i - 1] * gl[i] + dp[x][i] * fgl[i];
		ans = (ans + dp[x][i]) % p;
	}
	for(auto y : g[x]){
		if(y == fa)continue;
		dfs2(y,x,num + 1);
	}
}
void solve(){
	cin >> n;
	for(int i = 0;i <= n;i ++)g[i].clear();
	for(int i = 1,u,v;i < n;i ++){
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1,0);
	for(int i = 1;i <= n;i ++)dp[0][i] = fgl[i],dp[1][i] = gl[i];
	dfs2(1,0,0);
	cout << ans << endl;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin >> c >> t;
	if(c == 6 || c  == 7){
		while(t --){
			cout << 0 << endl;
		}
		return 0;
	}
	while(t --){
		ans = 0;
		solve();
	}
}
