//SN-1014 
#include <bits/stdc++.h>
using namespace std;
#define int long long

namespace a {
	int C;
	const int N = 4000;
	int n, k;
	string s;
	int minn; string ans;
	void dfs(string t, int u, int l, int c) {
		if(l < 0) return; 
		if(l == 0) {
			minn = min(minn, u);
			ans = t;
			return;
		}
		if(u >= minn) return;	
		if(C >= 1 && C <= 3 && t.size() > 15) return;
		dfs("0" + t, u + 1, l - t.size() - 1, 0);
		dfs("1" + t, u + 1, l - c, c + 1);
		
	}
	void b(int _) { C = _, minn = 1e9, ans = "";
		cin >> n >> k;
		cin >> s; 
		if(s == "1") {
			cout << "10\n";
			return;
		}
		if(s == "0") {
			cout << "Impossible\n";
			return;
		}
		k -= (n + 2) * (n - 1) / 2;
		int c = s.size();
		for(int i = 0; i < s.size(); i++) {
			if(s[i] == '0') {
				c = i;
				break;
			}
		}
		/*
		if(C >= 4 && C <= 6) {
			sp0();
			return;
		}
		if(C >= 7 && C <= 9) {
			sp1();
			return;
		}
		*/
		dfs(s, 1, k, c);
		if(ans == "") {
			cout << "Impossible\n";
			return;
		}
		cout << ans << endl;
	}
}

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int C, T;
	cin >> C >> T;
	while(T--)
		a::b(C);
	return 0;
}
