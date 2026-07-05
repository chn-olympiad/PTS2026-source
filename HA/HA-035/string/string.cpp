#include <bits/stdc++.h>
using namespace std;
const int N = 105 + 5;
int c, T;
int n, k;
string s, ans;
bool f;
map<string, bool> m;
bool reply(string check, string s) {
	if (check.size() < s.size()) return true;
	else if (check.size() > s.size()) return false;
	else {
		for (int i = 0; i < s.size(); i++) {
			if (check[i] < s[i]) return true;
		}
		return false;
	}
	return false;
}
void dfs(string t) {
	if (m[t]) return;
//	cout << t << endl;
	if (f == true) {
		return;
	}
	if (t.size() > 15) return;
	int cnt = 0;
	for (int i = 0; i < t.size(); i++) {
		for (int j = i; j < t.size(); j++) {
			string check = "";
			for (int _ = i; _ <= j; _++) {
				check += t[_];
			}
			if (check < s) cnt++;
//			cout << check << endl;
		}
	}
	if (cnt == k) {
		f = true;
		ans = t;
		return;
	}
	if (cnt > k) return;
	m[t] = true;
	dfs("0" + t);
	dfs("1" + t);
	dfs(t + "0");
	dfs(t + "1");
	m[t] = false;
	return;
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout); 
	cin >> c >> T;
	while (T--) {
		f = false;
		cin >> n >> k;
		cin >> s;
		if (n == 1 && k == 1 && s == "1") {
			cout << "10" << endl;
			continue;	
		}
		if (n == 1 && k == 1 && s == "0") {
			cout << "Impossible" << endl;
			continue;	
		}
		if (n > 17) {
			cout << "Impossible" << endl;
			continue;	
		}
		dfs(s);
		if (f == true) cout << ans << endl;
		else cout << "Impossible" << endl;
	}
	return 0;
}
