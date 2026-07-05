#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int c, t, n;
vector<int> G[5005];
int p[1 << 20], l[5005], s[5005];
const int P = 998244353;

int qpow(int x, int y){
	int res = 1;
	for(; y; y >>= 1, x = 1ll * x * x % P){
		if(y & 1){
			res = 1ll * res * x % P;
		} 
	}
	return res;
}

void dfs(int x, int fa, int c){
	if(c & 1) p[c] = 0;
	int cnt = 0;
	for(auto y : G[x]){
		if(y == fa) continue;
		cnt++, dfs(y, x, c);
	}
	if(cnt == 0) return;
	int tot = 0;
	for(auto y : G[x]){
		if(y != fa && ((c >> (y - 1)) & 1)) tot++;
	}
	if(tot != 1) p[c] = 0;
	int sum = 0, s = 0;
	for(auto y : G[x]){
		if(y != fa){
			sum += l[y];
			if((c >> (y - 1)) & 1) s = l[y], l[x] = l[y] + 1;
		}
	}
	p[c] = 1ll * p[c] * s % P * qpow(sum, P - 2) % P;
}

void dfs2(int x, int fa, int c, int cnt){
	s[x] += 1ll * cnt * p[c] % P;
	s[x] %= P; 
	for(auto y : G[x]){
		if(y != fa){
			if((c >> (y - 1)) & 1){
				dfs2(y, x, c, cnt);
			}else{
				dfs2(y, x, c, cnt + 1);
			}
		}
	}	
}

void solve1(){
	for(int i = 0; i < (1 << n); i++){
		p[i] = 1;
		for(int j = 1; j <= n; j++){
			l[j] = 1;
		}
		dfs(1, 0, i);
	}
	for(int i = 1; i <= n; i++){
		s[i] = 0;
	}
	for(int i = 0; i < (1 << n); i++){
		dfs2(1, 0, i, 0);
	}
	int ans = 0;
	for(int i = 1; i <= n; i++){
		ans = (ans + s[i]) % P;
	}
	cout << ans << endl;
}

void solve2(){
	cout << 0 << endl;	
}

void solve(){
	cin >> n;
	for(int i = 1; i <= n; i++){
		G[i].clear(); 
	}
	for(int i = 1; i < n; i++){
		int u, v; cin >> u >> v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(c == 0 || (c >= 1 && c <= 5)){
		solve1();
	}else{
		solve2(); 
	}
}

int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> c >> t;
	while(t--) solve();
	return 0;
}
