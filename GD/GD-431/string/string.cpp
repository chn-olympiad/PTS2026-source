#include <bits/stdc++.h>
using namespace std;

int c, t, n, k;
int a[2005], ta[2005];
string str, ans = "";
void dfs(string s, int sum, int ssum) {
	if (sum == 0) {
		int cnt = 0, flag = 0;
		for (int l = 0; l < s.size(); l++) {
			for (int r = l; r < s.size(); r++) {
				string ts = "";
				for (int i = l; i <= r; i++) ts += s[i];
				if (ts < str) cnt++;
				if (ts == str) flag = 1; 
			}
		}
		if (cnt == ssum && flag) ans = s;
		return ;
	}
	if (ans != "") return ;
	dfs(s+'0', sum-1, ssum), dfs(s+'1', sum-1, ssum);
} 
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> c >> t;
	while (t--) {
		cin >> n >> k >> str;
		if (c <= 3) {
			ans = "";
			for (int len = n; len <= 15; len++) {
				dfs("", len, k);
				if (ans != "") break;
			}
			if (ans != "") cout << ans << '\n';
			else cout << "Impossible" << '\n';
		}
		else if (c <= 6) {
			memset(a, 0, sizeof a);
			memset(ta, 0, sizeof ta);
			int sum = 0, tcur = 0;
			a[1] = 1;
			for (int i = 2; i <= n; i++) sum += i, a[i] = sum+1;
			a[n] = sum;
//			cout << sum << endl;
//			cout << sum << " " << k << endl;
			if (a[n] > k) {
				cout << "Impossible" << '\n';
				continue;
			}
			int cur = n;
			while (a[cur] <= k) a[cur+1] = a[cur]+n-1, cur++;
			cur--;
			string ttt = "";
			for (int i = 1; i <= cur; i++) {
//				cout << i << endl;
				int tt = k, tcur = 0;
				ta[++tcur] = i, tt -= a[i];
				while (tt > 0) {
					int curr = 0;
					if (a[cur] <= tt) curr = cur;
					else if (tt == 1) curr = 1;
					else curr = lower_bound(a+1, a+cur+1, tt)-a-1;
//					cout << a[curr] << " " << tt << endl;
					ta[++tcur] = curr, tt -= a[curr];
				}
//				cout << tt << endl;
				string tttt = "";
				for (int j = 1; j <= tcur; j++) {
					for (int jj = 1; jj <= ta[j]; jj++) tttt += '0';
					if (j != tcur) tttt += '1';
				}
				if (ttt == "") ttt = tttt;
				else if (ttt.size() >= tttt.size()) ttt = tttt;
			}
			cout << ttt << '\n';
		}
	}
	return 0;
}
