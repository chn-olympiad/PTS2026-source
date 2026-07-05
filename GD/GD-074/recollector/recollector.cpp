#include<bits/stdc++.h>
#define ll long long
#define F first
#define S second
#define pii pair<int, int>
#define vc vector
#define vci vc<int>
#define psb push_back
using namespace std;
const ll md = 998244353;
int c, t, n;
ll dp[5005][5005], cdp[5005][5005], ccdp[5005], to[5005], ans, mx[5005], ny[5005];
vci g[5005];
ll ksm(ll a, ll b){
	ll ans = 1;
	while(b){
		if(b % 2) ans = ans * a % md;
		a = a * a % md;
		b /= 2;
	}
	return ans;
}
void dfs(int u, int f){
	ll fl = 0;
	for(int v : g[u]){
		if(v == f) continue;
		dfs(v, u);
		fl = 1;
		mx[u] = max(mx[u], mx[v] + 1);
	}
	if(!fl){
		dp[u][1] = mx[u] = 1;
		return ;
	}
	ll cnt = 0, sum = 0;
	ccdp[0] = 1;
	for(int v : g[u]){
		if(v == f) continue;
		for(int i = 0; i <= cnt; i++) cdp[v][i] = ccdp[i];
		for(int i = cnt; i >= 0; i--){
			for(int j = mx[v]; j; j--) ccdp[i + j] = (ccdp[i + j] + dp[v][j] * ccdp[i]) % md;
			ccdp[i] = 0;
		}
		cnt += mx[v];
	}
	for(int i = 1; i <= cnt; i++) ccdp[i] = 0;
	ccdp[0] = 1;
	for(int x = g[u].size() - 1; x >= 0; x--){
		int v = g[u][x];
		if(v == f) continue;
		for(int i = cnt - mx[v] - sum; i >= 0; i--){
			for(int j = sum; j >= 1; j--) cdp[v][i + j] = (cdp[v][i + j] + cdp[v][i] * ccdp[j]) % md;
			cdp[v][i] = cdp[v][i] * ccdp[0] % md;
		}
		for(int i = sum; i >= 0; i--){
			for(int j = mx[v]; j; j--) ccdp[i + j] = (ccdp[i + j] + dp[v][j] * ccdp[i]) % md;
			ccdp[i] = 0;
		}
		sum += mx[v];
	}
	for(int i = 1; i <= cnt; i++) ccdp[i] = 0;
	for(int v : g[u]){
		if(v == f) continue;
		for(int j = 1; j <= mx[v]; j++){
			ll y = dp[v][j] * j % md;
			for(int k = 0; k <= cnt - mx[v]; k++){
				ll x = cdp[v][k] * ny[k + j] % md * y % md;
//				cout << v << ' ' << cdp[v][k] << ' ' << y << ' ' << x << endl;
				dp[u][j + 1] += x;
				to[v] += x;
			}
		}
		to[v] %= md;
		to[v] = 1 - to[v];
		to[v] += md;
		to[v] %= md;
//		cout << v << ' ' << to[v] << endl;
	}
	for(int v : g[u]){
		if(v == f) continue;
		for(int i = 0; i <= cnt - mx[v]; i++) cdp[v][i] = 0;
	}
//	cout << u << ':' << endl;
	for(int i = 1; i <= mx[u]; i++) dp[u][i] %= md;//, cout << dp[u][i] << ' ';
//	cout << endl;
//	cout << endl;
}
void get(int u, int f, ll d){
//	cout << d << "!!!!" << endl;
	d %= md;
	ans += d;
	ans %= md;
//	cout << ans << ' ' << d << endl;
	for(int v : g[u])
		if(v != f) get(v, u, d + to[v]);
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	for(int i = 1; i <= 5000; i++) ny[i] = ksm(i, md - 2);
//	cout << ksm()
	while(t--){
		for(int i = 1; i <= n; i++)
			for(int j = 1; j <= mx[i]; j++) dp[i][j] = 0;
		for(int i = 1; i <= n; i++) g[i].clear(), to[i] = mx[i] = 0;
		ans = 0;
		cin >> n;
		for(int i = 1, a, b; i < n; i++){
			cin >> a >> b;
			g[a].psb(b);
			g[b].psb(a);
		}
		dfs(1, 0);
		get(1, 0, 0ll);
		cout << ans << endl;
	}
	return 0;
}
