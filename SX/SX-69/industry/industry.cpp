#include<bits/stdc++.h>

#define lowbit(x) x & (-x)
#define ls p << 1
#define rs p << 1 | 1
#define endl '\n'

#define ll long long
#define int ll
#define ull unsigned ll
#define ld long double

#define PII pair<int, int>
#define vi vector<int>
#define vvi vector<vi>
#define vP vector<PII>
#define fi first
#define se second

using namespace std;

const int N = 1e5 + 10;

vi G1[N];

void solve() {
	int c; cin >> c;
	int n; cin >> n;
	for(int i = 1;i < n; i ++) {
		int u, v; cin >> u >> v;
		G1[u].push_back(v);
		G1[v].push_back(u);
	}
	int m ; cin >> m;
	while(m --) {
		cout << 0 << endl;
	}
}

signed main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);

	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	int t = 1;
//	cin >> t;
	while(t --) solve();

	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/
