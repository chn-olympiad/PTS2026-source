#include<bits/stdc++.h>
#define int long long
using namespace std;
const int sq = 0;
const int maxn = 5005;
const int inf = 998244353;
vector<int> v[maxn];
//int si[maxn], len[maxn], son[maxn], all[maxn];
struct S{
	int x, y;
};
int n, len[maxn];
S ja(S a, S b){
	int w = a.y * b.y;
	int h = a.x * b.y + b.x * a.y;
	int p = __gcd(w, h);
	return {h / p, w / p};
}
S ce(S a, S b){
	int w = a.y * b.y;
	int h = a.x * b.x;
	int p = __gcd(w, h);
	return {h / p, w / p};
}
S dp[maxn][maxn], g[maxn][maxn], pp[maxn];
void dfs(int x, int f){
	si[x] = 1, son[x] = all[x] = 0;
	for(int i : v[x]){
		if(i == f) continue;
		dfs(i, x);
		len[x] = max(len[x], len[i]);
	}
	len[x]++;
	if(v[x].size() == 1){
		dp[x][1].x = dp[x][1].y = 1;
	}
	for(int i : v[x]){
		if(i == f) continue;
		for(int j = 1;j <= n;j++) pp[j].x = pp[j].y = 0;
		pp[0].x = pp[0].y = 1;
		for(int j : v[x]){
			if(j == f || j == i) continue;
			for(int k = 1;k <= len[i];k++){
				for(int f = n;f >= k;f--) pp[f] = ja(pp[f], ce(dp[j][k], pp[f - k]));
			}
		}
		for(int j = 1;j <= n;j++){
			for(int k = 1;k <= n;k++){
				g[x][i] = ja(g[x][i], ce(ce(dp[i][j], pp[k]), {j, k}));
			}
		}
	}
//	cout << x << ' ' << si[x] << ' ' << len[x] << ' ' << son[x] << ' ' << all[x] << endl;
}
S ans;
void dfs1(int x, int f, vector<S> p){
	int k = p.size();
	p.push_back({0, 1});
//	cout << x << "-----" << endl;
//	if(x == 2){
//		p[0] = {11, 20};
//		p[1] = {9, 20};
//	}else if(x == 3){
//		p[0] = {9, 20};
//		p[1] = {11, 20};
//	}
	for(int i = 1;i < k;i++){
		ans = ja(ans, ce(p[i], {i, 1}));
//		S m = ce(p[i], {i, 1});
//		cout << i << ' ' << m.x << ' ' << m.y << endl;
	} 
	for(int i : v[x]){
		if(i == f) continue;
		vector<S> now;
		now.clear();
		now.push_back(ce(p[0], {len[i], all[x]}));
		for(int j = 1;j <= k;j++) now.push_back(ja(ce(p[j - 1], {all[x] - len[i], all[x]}), ce(p[j], {len[i], all[x]})));
		dfs1(i, x, now);
	}
}
int pow1(int x, int d){
	if(d == 0) return 1ll;
	if(d == 1) return x % inf;
	int p = pow1(x, d / 2) % inf;
	if(d % 2) return p * p % inf * x % inf;
	return p * p % inf;
}
signed main(){
//	freopen("recollector2.in", "r", stdin);
//	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
//	int kk = 549034400;
//	for(int i = 1;i <= 30;i++) cout << i << ' ' << (kk * i) % inf << endl;
//	return 0;
	int id, t;
	cin >> id >> t;
	while(t--){
		cin >> n;
		for(int i = 1;i <= n;i++) v[i].clear();
		for(int i = 1;i < n;i++){
			int x, y;
			cin >> x >> y;
			v[x].push_back(y);
			v[y].push_back(x);
		}
		for(int i = 1;i <= n;i++){
			for(int j = 1;j <= n;j++) dp[i][j].x = dp[i][j].y = g[i][j].x = g[i][j].y = 0; 
		}
		ans.x = 0, ans.y = 1;
		dfs(1, 0);
		vector<S> p;
		p.clear();
		p.push_back({1, 1});
		dfs1(1, 0, p);
		cout << ans.x << ' ' << ans.y << endl;
		cout << (ans.x * pow1(ans.y % inf, inf - 2) % inf) << endl;;
	}
//	int qc;
//	cout << (&qc - &sq) / 1024 / 1024 << " MiB";
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8


0 1
5
1 2
1 3
2 4
2 5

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
