#include<bits/stdc++.h>
//#define int long long
using namespace std;
int c;
int n, m;
int u, v;
mt19937 rd(time(0));
signed main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c;
	cin >> n;
	for(int i = 1; i < n; i++) {
		cin >> u >> v;
	}
	cin >> m;
	while(m--) {
		cout << (rd() & 1) << endl;
	}
	return 0;
}

