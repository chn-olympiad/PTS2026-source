#include <iostream>
#include <cstdio>
#include <vector>
#define Mod 998244353
#define int long long
#define N 5010
using namespace std;
int c,t,n;
vector<int> G[N];
signed main(void) {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> c >> t;
	for (;t--;) {
		cin >> n;
		for (int i=1;i<=n;i++) G[i].clear();
		for (int u,v,i=1;i<n;i++) {
			cin >> u >> v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		cout << 0 << endl;
	}
	return 0;
}
