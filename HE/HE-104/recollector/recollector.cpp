#include <bits/stdc++.h>
using namespace std;
int c,t;
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin >> c >> t;
	while (t--) {
		int n,u,v,cnt;
		cin >> n;
		for (int i=1; i<n; i++) {
			cin >> u >> v;
			if (v=u+1) cnt++;
		}
		if (cnt==n-1) {
			cout << 0 << endl;

		}
	}
	return 0;
}
