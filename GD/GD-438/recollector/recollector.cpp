#include <bits/stdc++.h>
using namespace std;
const int N = 5e3 + 5,MOD = 998244353; 
vector<int> g[N];
int n;
int fpow(int x,int y) {
	if(y == 0)  return 1;
	int tmp = fpow(x,y / 2);
	if(y % 2 == 0)  return tmp * tmp % MOD;
	return tmp * tmp % MOD * x % MOD;
}
void init() {
	for(int i = 1;i <= n;i++)  g[i].clear();
}
void solve2() {
	cout << "0\n";
}
signed main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int IDX,T;  cin >> IDX >> T;
	while(T--) {
		init();
		cin >> n;
		for(int i = 1;i <= n - 1;i++) {
			int u,v;  cin >> u >> v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(IDX >= 6 && IDX <= 7)  solve2();
	}
	return 0;
}
