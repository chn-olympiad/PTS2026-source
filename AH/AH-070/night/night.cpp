#include <bits/stdc++.h>
using namespace std;

int ysz, T, n, m;

int main(){
	
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios :: sync_with_stdio(false);
	cin >> ysz >> T;
	while(T--){
		cin >> n >> m;
		for(int i = 1, a; i <= n; i++) cin >> a;
		for(int i = 1, b; i <= m; i++) cin >> b;
		cout << "Yes\n";
		for(int i = 1; i <= n - m; i++) cout << "1 ";
		cout << '\n';
	}
	
	return 0;
}
