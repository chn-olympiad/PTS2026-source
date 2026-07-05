#include<bits/stdc++.h>

using namespace std;

const int N = 205;

int c, t, n, k;

string s, ans, b[N * N];

queue <string> q;

void work(string x) {
	if(x.size() < n) {
		return;
	}

	string s1 = x;
	int tot = x.size();

	bool tg = 0;
	int w = 0;

	for(int i = 0; i < tot; i ++) {
		string s2 = "";

		for(int j = i; j < tot; j ++) {
			s2 = s2 + s1[j];

			if(s2 == s) {
				tg = 1;
			}

			if(s2 < s) {
				w ++;
			}
		}
	}

	if(tg && w == k) {
		ans = s1;
	}

	// if(k == 9)
	// 	cout << s1 << ' ' << w << ' ' << tg << '\n';
}

void bfs(string x) {
	work(x);

	if(x.size() >= 15) {
		return;
	}

	q.push(x + '0');
	q.push(x + '1');
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);

	cin >> c >> t;

	while(t --) {
		cin >> n >> k >> s;
		ans = "Impossible";

		if(c >= 1 && c <= 3) {
			q.push("");

			while(q.size() && ans == "Impossible") {
				bfs(q.front());
				q.pop();
			}
		}
		else if(c >= 4 && c <= 6) {
			int w = (2 + n) * (n - 1) / 2;

			if(w <= k) {
				ans = "";

				for(int i = 1; i <= n; i ++) {
					ans = ans + '0';
				}

				int cnt = 0, cnt = 0;

				while(k - w) {
					w += n - 1;
					cnt ++;
				}

				if(k - w < 0) {

				}
			}
		}

		cout << ans << '\n';
	}

	return 0;
}