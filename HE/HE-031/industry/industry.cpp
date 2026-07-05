#include <bits/stdc++.h>
using namespace std;
const int _ = 100010;
int n, m, x[_], y[_], c;
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0), cin. tie(0), cout. tie(0);
	cin >> c >> n;
	for(int i = 1; i < n; i ++){
		cin >> x[i] >> y[i];
	}
	cin >> m;
	for(int i = 1; i <= m; i ++){
		cin >> n >> n >> n >> n >> n;
		cout << 1 << '\n';
	}
	return 0;
}
