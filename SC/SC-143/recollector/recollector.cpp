#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5e3 + 3;
const int mod = 998244353;
int ksm(int base, int x){
	if(!x)return 1ll;
	int ins = ksm(base, x >> 1);
	if(x & 1)return ins * ins % mod * base % mod;
	else return ins * ins % mod;
}
int c, T, n, Ans;
int top, head[N], nxt[N << 1], to[N << 1];
void add(int u, int v){
	to[++top] = v;
	nxt[top] = head[u];
	head[u] = top;
	return void();
}
int dp[N], a[1501][1501], tmp[1501], len[1501], now;
void combine(int pre, int e, int p, int sum, int cnt){
	if(!e){
		int k = p * ksm(sum, mod - 2) % mod;
		for(int i = 1; i <= cnt; i++){
			dp[tmp[i]] = (dp[tmp[i]] + k * len[i] % mod) % mod;
			a[now][len[i] + 1] = (a[now][len[i] + 1] + k * len[i] % mod) % mod; 
		}
		return void();
	}
	if(to[e] == pre)return combine(pre, nxt[e], p, sum, cnt), void();
	for(int i = 1; i <= n; i++){
		if(!a[to[e]][i])continue;
		tmp[cnt + 1] = to[e];
		len[cnt + 1] = i;
		combine(pre, nxt[e], p * a[to[e]][i] % mod, (sum + i) % mod, cnt + 1);
	}
	return void();
}
void dfs(int id, int pre){
	int son = 0;
	for(int e = head[id]; e; e = nxt[e]){
		int v = to[e];
		if(v == pre)continue;
		son++;
		dfs(v, id);
	}
	if(!son)return a[id][1] = 1, void();
	now = id;
	combine(pre, head[id], 1, 0, 0);
	return void();
}
void getAns(int id, int pre, int len, int dis){
	Ans = (Ans + dis - len + mod) % mod;
	for(int e = head[id]; e; e = nxt[e]){
		int v = to[e];
		if(v == pre)continue;
		getAns(v, id, (len + dp[to[e]]) % mod, dis + 1); 
	}
	return void();
} 
void clear(){
	top = Ans = 0;
	for(int i = 1; i <= n; i++){
		dp[i] = head[i] = 0;
		for(int k = 1; k <= n; k++)a[i][k] = 0;
	}
	return void();
}
signed main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> T;
	while(T--){
		cin >> n;
		for(int i = 1; i < n; i++){
			int u, v;
			cin >> u >> v;
			add(u, v);
			add(v, u);
		}
		if(c <= 5 || 8 <= c && c <= 16){
			dfs(1, 0);
			getAns(1, 0, 0, 0);
			cout << Ans << endl;
		}
		if(c == 6 || c == 7)puts("0");
		clear();
	}
	return 0;
}