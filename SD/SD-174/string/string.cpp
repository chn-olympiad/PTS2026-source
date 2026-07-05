#include <bits/stdc++.h>
using namespace std;

const int N = 210;
int c, T, n, k;
string s;
vector<string> v[20];
bool flag;

void dfs(int it, string now) {
	if(it == 16) return;
	if(now.length()) v[now.length()].push_back(now);
	dfs(it + 1, now + '0');
	dfs(it + 1, now + '1');
}

bool check(string str) {
	int cnt = 0, m = str.length();
	str = " " + str;
	for(int i = 1; i <= m; i++) { // ×Ó´®³¤¶È
		for(int l = 1; l + i - 1 <= m; l++) {
			if(str[l] > s[0]) continue;
			int r = l + i - 1;
			string _s = "";
			for(int j = l; j <= r; j++)
				_s += str[j];
//			cout << _s << "\n";
			if(_s < s) {
				++cnt;
				if(cnt > k) break;
			} else if(_s == s) flag = 1;
		}
	}
//	cout << "cnt = " << cnt << "\n";
	return (cnt == k);
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &c, &T);
	dfs(1, "");
	while(T--) {
		scanf("%d%d", &n, &k);
		cin >> s;
		bool t = 0;
		string ans = "";
		for(int m = n; m <= 15; m++) {
			for(auto str : v[m]) {
				flag = 0;
				bool tflag = check(str);
				if(tflag && flag) {
					t = 1;
					ans = str;
					break;
				}
			}
			if(t) break;
		}
		if(t) cout << ans << "\n";
		else puts("Impossible");
	}
	return 0;
}
