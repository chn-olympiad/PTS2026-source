//test version!!!
#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
int power(int u,int v) {
	int ans = 1; while(v) {
		if(v&1) ans = ans*u%mod;
		u = u*u%mod; v >>= 1;
	} return ans;
}
int inv[5005];
int c,T,n,siz[5005],dd[5005],dp[5005][5005],h[5005],hh[5005]; vector<int> vec[5005];
int ans = 0,dep[5005],sum = 0;
void dfs(int now,int pa) {
	dd[now] = 0; siz[now] = 1; dep[now] = dep[pa]+1; sum += dep[now]-1;
	for(auto& v:vec[now]) {
		if(v == pa) {swap(v,vec[now].back()); vec[now].pop_back(); break;}
	}
	for(auto v:vec[now]) {
		if(v == pa) continue;
		dfs(v,now); dd[now] = max(dd[now],dd[v]);
		siz[now] += siz[v];
	} dd[now]++;
	if(siz[now] == 1) {dp[now][1] = 1; return ;}
	memset(hh,0,sizeof(hh));
	hh[0] = 1; int sum = 0;
	for(auto v:vec[now]) {
		for(int i = sum; i >= 0; i--) {
			for(int j = dd[v]; j >= 1; j--) (hh[i+j] += hh[i]*dp[v][j]) %= mod;
			hh[i] = 0;
		} sum += dd[v];
	}
	for(auto v:vec[now]) {
		int x = 0;
		for(int i = 1; i <= dd[v]; i++) if(dp[v][i]) {x = i; break;}
		int ii = power(dp[v][x],mod-2);
		for(int i = 0; i <= sum-dd[v]; i++) {
			int q = i+x; h[i] = hh[q];
			for(int j = x+1; j <= dd[v] && j <= q; j++) h[i] = (h[i]+mod-h[q-j]*dp[v][j]%mod)%mod;
			h[i] = h[i]*ii%mod;
		}
		for(int i = sum-dd[v]; i >= 0; i--) {
			for(int j = 1; j <= dd[v]; j++) {
				int s = h[i]*dp[v][j]%mod*inv[i+j]%mod*j%mod;
				(dp[now][j+1] += s) %= mod; (ans += s*siz[v]) %= mod;
			}
		}
		for(int i = 0; i <= sum; i++) h[i] = 0;
	}
	//for(int i = 1; i <= dd[now]; i++) cout << dp[now][i] <<' '; cout << now << endl;
}
void solve() {
	memset(dp,0,sizeof(dp));
	cin >> n; for(int i = 1; i < n; i++) {
		int u,v; cin >> u >> v;
		vec[u].push_back(v); vec[v].push_back(u);
	} ans = sum = 0; dfs(1,0);
	for(int i = 1; i <= n; i++) vec[i].clear();
	printf("%lld\n",(sum+mod-ans)%mod); //cout << endl;
}
signed main() {
	freopen("recollector.in","r",stdin); freopen("recollector.out","w",stdout);
	for(int i = 1; i <= 5002; i++) inv[i] = power(i,mod-2);
	cin.tie(0)->sync_with_stdio(false);
	cin >> c >> T; while(T--) solve();
	return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
//so god help me. 
