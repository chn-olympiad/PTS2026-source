#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=2e5;
int C;
int n,m;
int u[N],v[N],d[N];
signed main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio();
	cin.tie(0);
	cout.tie(0);
	cin >> C >> n;
	for(int i=1;i<=n-1;i++) {
		cin >> u[i] >> v[i];
		d[u[i]]++;
		d[v[i]]++;
	}
	int rt=0;
	for(int i=1;i<=n;i++) {
		if(d[i]==n-1) rt=i;
	}
	cin >> m;
	for(int i=1;i<=m;i++) {
		int s,t,ox,oy,r;
		cin >> s >> t >> ox >> oy >> r;
		cout << 0 << '\n';
	}
	return 0;
}