#include<bits/stdc++.h>

using namespace std;

const int N = 255;

int n, m, c, t, a[N], b[N];

bool vis;

vector <int> ans;

void dfs(deque <int> x, vector <int> y) {
	if(x.size() == m) {
		bool tg = 0;

		for(int i = 1; i <= m; i ++) {
			if(x.front() != b[i]) {
				tg = 1;
				break;
			}

			x.pop_front();
		}

		if(!tg) {
			ans = y;
			vis = 1;
		}

		return;
	}

	deque <int> z = x;
	int w1 = z.front();
	z.pop_front();
	int w2 = z.front();
	z.pop_front();
	z.push_back(w1 ^ w2);
	vector <int> y1 = y;
	y1.push_back(1);
	dfs(z, y1);
	z = x;
	y1 = y;
	w1 = z.back();
	z.pop_back();
	w2 = z.back();
	z.pop_back();
	z.push_front(w1 ^ w2);
	y1.push_back(2);
	dfs(z, y1);
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);

	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);

	cin >> c >> t;
	// cout << c << ' ' << t << '\n';

	while(t --) {
		vis = 0;
		cin >> n >> m;

		for(int i = 1; i <= n; i ++) {
			cin >> a[i];
		}

		for(int i = 1; i <= m; i ++) {
			cin >> b[i];
		}

		if(c == 1 || c == 2) {
			deque <int> v1;
			vector <int> v2;
			v1.clear(), v2.clear();

			for(int i = 1; i <= n; i ++) {
				v1.push_back(a[i]);
			}

			dfs(v1, v2);

			if(vis) {
				cout << "Yes\n";

				for(auto it : ans) {
					cout << it << ' ';
				}

				cout << '\n';
			}
			else {
				cout << "No\n";
			}
		}
		else if(c == 3) {
			int w = 0;

			for(int i = 1; i <= n; i ++) {
				w ^= a[i];
			}

			if(w == b[1]) {
				cout << "Yes\n";

				for(int i = 1; i < n; i ++) {
					cout << 1 << ' ';
				}

				cout << '\n';
			}
			else {
				cout << "No\n";
			}
 		}
	}

	return 0;
}