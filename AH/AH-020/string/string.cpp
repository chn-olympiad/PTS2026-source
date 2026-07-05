#include<bits/stdc++.h>
#define rep(i, l, r) for (int i = l; i <= r; ++i)
#define irep(i, r, l) for (int i = r; i >= l; --i)
using namespace std;


const int N = 55, M = 2005;

stack <int> st;
pair <int, int> dp[M][N];

int main () {
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);
	int c, T, n, k, ans, fullcur, cur;
	bool flag;
	string s;
	cin >> c >> T;
	if (c >= 4 && c <= 6) {
		while (T--) {
			cin >> n >> k >> s, k -= n * (n + 1) / 2 - 1, ans = INT_MAX / 2, flag = false;
			if (k < 0) cout << "Impossible" << endl;
			else {
				rep (i, 0, M - 3) rep (j, 0, N - 3) dp[i][j].first = INT_MAX / 2;
				dp[0][0].first = 1;
				rep (i, 0, k - 1) {
					irep (j, n - 2, 0) {
						if (j < n - 2) dp[i + j + 1][j + 1].first = min (dp[i][j].first + 1, dp[i + j + 1][j + 1].first);
						if (dp[i][j].first < dp[i][0].first) dp[i][0] = make_pair (dp[i][j].first + 1, j);
					}
				}
				rep (i, 0, k / (n - 1)) rep (j, 0, n - 2) ans = min (ans, i + dp[k - (n - 1) * i][j].first);
				if (k % (n - 1) == 0) {
					cout << s;
					rep (i, 1, k / (n - 1)) cout << 0;
					cout << endl;
					continue;
				}
				rep (i, 0, k / (n - 1)) {
					rep (j, 0, n - 2) {
						if (i + dp[k - (n - 1) * i][j].first == ans) {
							cur = k - (n - 1) * i, fullcur = i;
							while (cur != 0) {
								if (j == 0) st.push (1), j = dp[cur][j].second;
								else st.push (0), cur = cur - j, --j;
							}
							flag = true;
							break;
						}
					}
					if (flag) break;
				}
				cout << s;
				rep (i, 1, fullcur) cout << 0;
				cout << 1;
				while (!st.empty ()) cout << st.top (), st.pop ();
				cout << endl;
			}
		}
		return 0;
	}
	if (c >= 7 && c <= 9) {
		while (T--) {
			cin >> n >> k >> s, k -= n * (n + 1) / 2 - 1;
			if (k < 0) cout << "Impossible" << endl;
			else {
				
			}
		}
	}
	return 0;
}
