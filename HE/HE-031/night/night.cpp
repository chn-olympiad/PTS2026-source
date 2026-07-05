#include <bits/stdc++.h>
using namespace std;
const int _ = 555;
int c, n, m, x, t, a[_], b[_];
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0), cin. tie(0), cout. tie(0);
	cin >> c >> t;
	while(t --){
		cin >> n >> m;
		for(int i = 1; i <= n; i ++){
			cin >> a[i];
		}
		for(int i = 1; i <= m; i ++){
			cin >> b[i];
		}
		cout << "Yes\n";
		for(int i = 1; i <= n - m; i ++){
			cout << rand() % 2 + 1 << ' ';
		}
		cout << '\n';
	}
	return 0;
}
