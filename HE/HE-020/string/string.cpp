#include <bits/stdc++.h>
using namespace std;
int c, T, K, n;
string s;
bool check(string t) {
	if(t.find(s) == -1) return false;
	int n = t.size();
	int k = 0;
	for(int len = 1; len <= n; len ++) {
		for(int l = 0; l + len - 1 < n; l ++) {
			string S = t.substr(l, len);
			if(S < s) k ++;
			if(k > K) return false;
		}
	}
	if(k == K) return true;
	return false;
}
void solve1() {
	bool flag = true;
	int len = s.size();
	string t;
	for(int n = len; n <= 15; n ++) {
		int mx = (1 << n) - 1;
		for(int i = 0; i <= mx; i ++) {
			t = "";
			for(int j = n - 1; j >= 0; j --) {
				if(i >> j & 1) {
					t += "1";
				}else {
					t += "0";
				}
			}
			if(check(t)) {
				cout << t << '\n';
				flag = false;
				return;
			}
		}
	}
	if(flag) cout << "Impossible" << '\n';
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL),cout.tie(NULL);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	while(T --) {
		cin >> n >> K;
		cin >> s;
		if(c <= 3) {
			solve1(); 
		}else if(c <= 6) {
			int x = (n + 2) * (n - 1) / 2;
			if((K >= x) && (K - x) % (n - 1) == 0) {
				int g = n + (K - x) / (n - 1);
				for(int i = 1; i <= g; i ++) cout << "0";
				cout << '\n';
			}else {
				cout << "Impossible" << '\n';
			}
		}
	}
	return 0;
}
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000


*/
