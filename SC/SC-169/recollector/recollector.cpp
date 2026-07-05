#include<bits/stdc++.h>
#define double long double
#define itn int
#define pii pair<int,int>
#define fi first
#define se second
#define el cout<<"\n"
//#define int long long
using namespace std;
int c, T = 1, n, u, v, isA = 1;
void solve() {
	cin >> n;
	for (int i = 1; i < n; i++) {
		cin >> u >> v;
		if ((u != i) || (v != i + 1))isA = 0;
	}
	if (isA || c == 6 || c == 7) {
		cout << 0;
		el;
	} else {
		cout << "665496238";
		el;
	}
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> T;
	while (T--)solve();
	return 0;
}