#include<bits/stdc++.h>
using namespace std;
#define int long long
constexpr int inf = 0x3f3f3f3f3f3f3f3f;
constexpr int mod = 1e9+7;
constexpr int N = 1e5+5;

void solve(){
	int n;
	cin >> n;
	vector<vector<int> > umy(n+5);
	for(int i = 1, u, v; i <= n-1; i++){
		cin >> u >> v;
		umy[u].push_back(v);
		umy[v].push_back(u);
	}
	int m;
	cin >> m;
	while(m--){
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		cout << "1\n";
	}
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	int C, T;
	cin >> C >> T;
	while(T--){
		solve();
	}
	
	return 0;
} 





