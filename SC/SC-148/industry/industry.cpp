#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
int c, n;
vector<int> edge[N];

namespace Sub1{
	int in[N], v;
	
	int f(int x, int y) {
		if(x != v) {
			if(x == y) return 1;
			if(y == v) return 2;
			if(y != v) return 3;
		}
		if(y != v) return 2; 
		return 1;
	}
	void solve() {
		cin >> n;
		for(int i = 1; i < n; i++) {
			int x, y; cin >> x >> y;
			in[x] ++, in[y] ++;	
		}
		for(int i = 1; i <= n; i++) {
			if(in[i] > 1) v = i;
		}
//		cout << v << "\n";
		int T; cin >> T;
		while(T--) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			vector<int> X, Y;
			if(ox == 0) {
				X = vector<int>{s};
			}
			else {
				if(s == v && t == v) {
					X = vector<int>{v};
				}
				else if(s == v || t == v) {
					X = vector<int>{s, t};
				}
				else X = vector<int> {s, t, v};
			}
			if(oy == 0) {
				Y = vector<int>{t};
			}
			else {
				if(s == v && t == v) {
					Y = vector<int>{v};
				}
				else if(s == v || t == v) {
					Y = vector<int>{s, t};
				}
				else Y = vector<int> {s, t, v};
			}
			int ans = 0;
			for(auto x : X) {
				for(auto y : Y) {
					ans += (f(x, y) <= r);
//					cout << x << " " << y << "\n";
				}
			}
			cout << ans << "\n";
 		}
	}
} 

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c;
	if(c == 1) {
		Sub1::solve();
	}
	return 0;
}