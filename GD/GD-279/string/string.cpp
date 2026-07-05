#include <bits/stdc++.h>
//#define int long long
#define INF 2e9

using namespace std;

typedef long long ll;

//const int N = ;
const int Mod = 998244353;

ll qpow(ll a, int b) {
	if (!a) return 0;
	ll res = 1;
	while (b) {
		if (b & 1) res = res * a % Mod;
		a = a * a % Mod, b >>= 1;
	}
	return res;
}

ll getinv(ll a) {
	return qpow(a, Mod - 2);
}

int n, k;
string s, ans;

int calc(string ns, string now, bool &ok) {
	int res = now < s; ok |= now == s;
//	printf("calc "); cout << ns << endl;
//	printf("calc fst res = %d\n", res);
	for (int i = ns.size() - 1; i >= 0; i --) {
		now = ns[i] + now;
		res += now < s, ok |= now == s;
	}
//	printf("calc lst res = %d\n", res);
	return res;
}

struct Node {
	string s; int cnt;
	bool ok;
};

queue<Node> q;

bool bfs() {
	while (!q.empty()) q.pop();
	q.push({"", 0, 0});
	while (!q.empty()) {
		string now = q.front().s; int cnt = q.front().cnt;
		bool ok = q.front().ok;
//		printf("DEBUG ");
//		cout << now << ' ' << cnt << endl;
		q.pop();
		if (cnt == k && ok) {
			ans = now; return 1;
		}
		if (cnt > k || (int)(now.size()) > 15) continue;
		bool ok1 = 0, ok2 = 0;
		q.push({now + '0', cnt + calc(now, "0", ok1), ok1 || ok});
		q.push({now + '1', cnt + calc(now, "1", ok2), ok2 || ok});
	}
	return 0;
}

int w[3005], v[3005];
int dp[3005][2], dp2[3005][2];

void print(int l, int times) {
	for (int i = 1; i <= times; i ++) {
		for (int j = 1; j <= l; j ++) ans += '0';
		ans += '1';
	}
}

void solvesp() {
	ans = "";
	for (int i = 0; i <= k; i ++) dp[i][0] = dp[i][1] = INF;
	dp[0][0] = 0;
	for (int j = 1; j <= 3000; j ++) {
		int v = j * (min(n - 1, j)) - (min(n - 1, j)) * (min(n - 2, j - 1)) / 2, w = j + 1;
		if (!v) break;
//		printf("j = %d, v = %d, w = %d\n", j, v, w);
		for (int l = 1; l * v <= k; l ++) {
//			printf("l = %d, v = %d, w = %d\n", l, v, w);
			for (int i = k; i >= l * v; i --) {
//				if (l == 337) printf("i = %d\n", i);
				dp[i][0] = min(dp[i][0], dp[i - l * v][0] + l * w);
				dp[i][1] = min(dp[i][1], dp[i - l * v][1] + l * w);
				if (j >= n) {
					dp[i][1] = min(dp[i][1], dp[i - l * v][0] + l * w);
				}
			}
		}
	}
//	return;
	if (dp[k][1] == INF) {
		cout << "Impossible\n"; return;
	}
	int nowf = 1;
	while (k) {
		bool turn = 0; 
		for (int j = 1; j <= 3000; j ++) {
			int v = j * (min(n - 1, j)) - (min(n - 1, j)) * (min(n - 2, j - 1)) / 2, w = j + 1;
			for (int l = 1; l * v <= k; l ++) {
				if (nowf) {
					if (dp[k][1] == dp[k - l * v][1] + l * w) {
						print(j, l); k -= l * v; turn = 1; break;
					} else if (j >= n && dp[k][1] == dp[k - l * v][0] + l * w) {
						print(j, l); nowf = 0; k -= l * v; turn = 1; break;
					}
				} else {
					if (dp[k][0] == dp[k - l * v][0] + l * w) {
						print(j, l); k -= l * v; turn = 1; break;
					}
				}
			}
			if (turn) break;
		}
	}
	for (int i = 0; i < (int)(ans.size()) - 1; i ++) cout << ans[i];
	cout << endl;
}

void solve() {
	cin >> n >> k >> s;
	ans = "";
	bool sp = 1; for (int i = 0; i < (int)s.size(); i ++) sp &= (s[i] == '0');
	if (sp) {
		solvesp();
		return;
	}
	if (bfs()) cout << ans << endl;
	else cout << "Impossible\n";
}

signed main() {
//	freopen("data.txt", "r", stdin);
//	freopen("2.txt", "w", stdout);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
//	ios::sync_with_stdio(0);
//	cin.tie(0), cout.tie(0);
	int c, t; cin >> c >> t;
	while (t --) solve();
	return 0;
}
