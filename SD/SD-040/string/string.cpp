#include <bits/stdc++.h>
using namespace std;
int c, T, n, k;
string s, t, ans;
void dfs(int pos) {
	if(pos + 1 >= ans.size()) return;
	int tl = t.size();
	bool f = 0;
	for(int l = 0, r = n - 1; r < tl; l++, r++)
		if(t.substr(l, n) == s) f = 1;
	int cnt = 0;
	for(int l = 0; l < tl; l++)
		for(int r = l; r < tl; r++)
			if(t.substr(l, r - l + 1) < s) cnt++;
	if(cnt == k && f && tl < ans.size()) {ans = t; return;}
	if(pos == 16) return;
	string tmp = t;
	t += '0'; dfs(pos + 1); t = tmp;
	t += '1'; dfs(pos + 1); t = tmp;
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	while(T--) {
		cin >> n >> k >> s;
		t = "";
		ans = "hywhywhywhywhywhyw";
		dfs(0);
		if(ans == "hywhywhywhywhywhyw") cout << "Impossible";
		else cout << ans;
		cout << '\n';
	}
}
