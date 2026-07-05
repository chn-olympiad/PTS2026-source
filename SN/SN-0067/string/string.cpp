//SN-0067 齐君豪  西安市含光中学 
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int c, t;
int n, k;
string s, ans;

int get_num(string ss) {
	int cnt = 0;
	for(int l = 0; l < ss.size(); l++)
		for(int len = 1; l + len - 1 < ss.size(); len++)
			if(ss.substr(l, len) < s) cnt++;
	return cnt;
}

void dfs(string ss) {
	if(ss.size() > 15)
		return;
	if(ss.size() > ans.size())
		return;
	if(get_num(ss) == k) {
		ans = ss;
		return;
	}
	dfs("0" + ss);
	dfs("1" + ss);
}

void _dfs(string ss) {
	if(ss.size() > 15)
		return;
	if(ss.size() > ans.size())
		return;
	if(get_num(ss) == k) {
		ans = ss;
		return;
	}
	_dfs(ss + "0");
	_dfs(ss + "1");
}

void solve() {
	cin >> n >> k;
	cin >> s;
	bool flag = true;
	for(int i = 0; i < s.size(); i++)
		if(s[i] != '0') {
			flag = false;
			break;
		}
	if(flag) {
		k -= get_num(s);
		if(k < 0) {
			printf("Impossible\n");
			return;
		}
		int cnt = n;
		while(k) {
			if(cnt - 1 <= k) {
				k -= (cnt - 1);
				cnt++;
				s = "0" + s;
			} else {
				cnt = 0;
				k -= 1;
				s = "01" + s;
			}
		}
		cout << s << "\n";
		return;
	}
	ans = "1111111111111111";
	dfs(s);
	_dfs(s);
	if(ans == "1111111111111111") cout << "Impossible\n";
	else cout << ans << "\n";
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	while(t--)
		solve();
	return 0;
}
