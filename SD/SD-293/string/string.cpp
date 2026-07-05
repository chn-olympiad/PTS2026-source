#include <iostream>
using namespace std;
const int MAXN = 210;
int C, T;
int n, k;
string s, res = "";
void ReadIn_() {
	cin >> n >> k >> s;
	res = "";
}
int MAXLEN = 15, len;
bool check(string s1) {
	bool flag = false;
	int cnt = 0, s1len = s1.size();
	for(int i = 0; i < s1len; i++) {
		for(int j = i; j < s1len; j++) {
			int l_ = j - i + 1;
			string tmp = s1.substr(i, l_);
			if(tmp == s) flag = true;
			if(tmp < s) cnt++;
		}
	}
	if(flag && cnt == k) return true;
	return false;
}
void dfs(string past, int id, int flag) {
	if(id == len) {
		if(check(past)) {
			res = past;
			return;
		}
		if(flag == 1) {
			if(len == MAXLEN) return;
			len++;
			dfs("", 0, 1);
		}
		return;
	}
	if(res != "") return;
	dfs(past + '0', id + 1, 0);
	if(res != "") return;
	dfs(past + '1', id + 1, flag); 
}
void solve1() {
	len = n;
	dfs("", 0, 1);
	if(res == "") cout << "Impossible" << endl;
	else cout << res << endl;
}
int dp[410][2010] = {0}, INF = 1e9; 
void solve2() {
	int v = n * (n + 1) / 2 - 1;
	if(v > k) {
		cout << "Impossible" << endl;
		return; 
	}
	int V[2010] = {0}, W[2010] = {0}, top = 1;
	for(int i = 1, j = 0;; i = min(i + 1, n - 1)) {
		j += i;
		if(j > k) break;
		V[top] = j, W[top] = top + 1;
		top++;
 	}
	for(int j = 1; j <= k; j++) dp[0][j] = -INF;
	for(int i = 1; i < top; i++) {
		for(int j = 1; j <= k; j++) {
			dp[i][j] = -INF;
			if(dp[i - 1][j] != -INF) dp[i][j] = dp[i - 1][j];
			if(j - V[i] >= 0 && dp[i][j - V[i]] != -INF) {
				if(dp[i][j] == -INF) dp[i][j] = dp[i][j - V[i]] + W[i];
				else dp[i][j] = min(dp[i][j], dp[i][j - V[i]] + W[i]);
			}
		}
	}
	int x_ = top - 1, y_ = k, tmp = 0;
	while(!(y_ == 0)) {
		if(dp[x_][y_] == dp[x_ - 1][y_]) x_--;
		else if(dp[x_][y_] == dp[x_][y_ - V[x_]] + W[x_]) {
			if(res != "") res += "1";
			for(int i = 1; i < W[x_]; i++) res += "0";
			y_ -= V[x_];
		}
	}
	cout << res << endl;
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> C >> T;
	while(T--) {
		ReadIn_();
		if(C >= 0 && C <= 3) solve1();
		if(C >= 4 && C <= 9) solve2();
	}
	return 0;
}
