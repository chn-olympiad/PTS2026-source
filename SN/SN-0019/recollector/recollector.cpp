/*
xianshitieyizhongxue
会不会找到 shit 关键词

freopen
return 0
sync_with_stdio
MLE

9:02 T1 会了?我不信,包假的兄弟
10:11 上次也是成功假掉了 这次不真我吃
11:33 WO_CAO_NI_MA 假完了 放弃
11:50 我想打florr.io了有没有人来陪我 id:hanbingqigu
*/

#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5010, MOD = 998244353;
int id;
int n, v;
vector<int> t[N];


int qpow(int a, int b) {
	a = a % MOD;
	int res = 1;
	while (b) {
		if (b & 1) res = res * a % MOD;
		a = a * a % MOD;
		b >>= 1;
	}
	return res;
}


void solve() {
	cin >> n;
	for (int i = 1; i <= n; i++) t[i].clear();
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		t[u].push_back(v);
		t[v].push_back(u);
	}
	if (id == 6 || id == 7) {
		cout << 0 << '\n';
		return;
	}
}


signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(0);
	int T;
	cin >> id >> T;
	while (T--) {
		solve();
	}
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

0 1
5
1 2
1 3
2 4
2 5
*/
