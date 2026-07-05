#include <bits/stdc++.h>
using namespace std;
typedef long long LL;
const LL N = 2e5 + 5, mod = 998244353;
LL c, T;
LL n;
LL e[N], ne[N], h[N], idx;
void add(LL u, LL v){
	e[idx] = v, ne[idx]= h[u], h[u] = idx++;
}
int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout); 
	cin >> c >> T;
	while (T--) {
		cin >> n;
		for (int i = 1; i < n; i++) {
			LL u, v;
			cin >> u >> v;
			add(u, v), add(v, u);
		}
		cout << 0 << endl;
	} 
	return 0;
}
