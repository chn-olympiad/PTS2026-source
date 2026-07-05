#include <bits/stdc++.h>
#define INF 0x3f3f3f3f
#define INF_LL 0x3f3f3f3f3f3f3f3f
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 5000 + 5;

int n, k;

string s;

namespace case1 {
	struct node {
		ull msk;
		int len, nxt;
		node() {}
		node(ull M, int L, int T) {
			msk = M, len = L, nxt = T;
		}
		void pf(int c) {
			msk = msk << 1 | c;
			++len;
		}
		void pb(int c, int T) {
			msk = msk | (ull(c) << len);
			nxt = T;
			++len;
		}
		void jp() {
			--len;
			nxt = msk >> len;
			msk = msk & ~(1ull << len);
		}
		bool operator<(const node &x) const {
			return (msk != x.msk ? msk < x.msk : (len != x.len ? len < x.len : nxt < x.nxt));
		}
	};
	map<node, int> id;
	node info[N];
	int lp[N];
	int tot, pre[N][2];

	vector<array<int, 6>> ct;
	int num;
	map<array<int, 4>, int> vis;

	int getpre(node x, int c) {
		x.pf(c);
		while (!id.count(x)) {
			assert(x.len >= 0);
			x.jp();
		}
		return id[x];
	}

	void work(int id) {
		if (!ct[id][0]) {
			return ;
		}
		cout << ct[id][4];
		work(ct[id][5]);
	}

	void solve() {

		id.clear();
		tot = 0;
		memset(info, 0, sizeof(info));

		id[node(0, 0, 0)] = 0;
		info[0] = node(0, 0, 0);
		id[node(0, 0, 1)] = 1;
		info[1] = node(0, 0, 1);
		tot = 1;
		for (int l = 1; l <= n; ++l) {
			node cur = node(0, 0, 0);
			for (int r = l; r <= n; ++r) {
				cur.pb(s[r] - '0', 0);
				if (!id.count(cur)) {
					id[cur] = ++tot;
					info[tot] = cur;
					lp[tot] = r - l + 1;
					for (int i = l; i <= r; ++i) {
						if (s[i] != s[i - l + 1]) {
							lp[tot] = i - l;
							break;
						}
					}
				}
				cur.nxt = 1;
				if (!id.count(cur)) {
					id[cur] = ++tot;
					info[tot] = cur;
					lp[tot] = r - l + 1;
					for (int i = l; i <= r; ++i) {
						if (s[i] != s[i - l + 1]) {
							lp[tot] = i - l;
							break;
						}
					}
				}
			}
		}
		for (int i = 0; i <= tot; ++i) {
			pre[i][0] = getpre(info[i], 0);
			pre[i][1] = getpre(info[i], 1);
		}

		vis.clear(), ct.clear();

		queue<int> qu;
		ct.push_back({0, 0, 0, 0, -1, -1});
		qu.push(0);
		while (!qu.empty()) {
			int ud = qu.front(); qu.pop();
			array<int, 6> u = ct[ud];
			if (u[1] == k && u[3]) {
				work(ud);
				cout << '\n';
				return ;
			}
			if (u[0] >= k + n) {
				continue;
			}
			array<int, 4> nxt;
			int p = u[2], q, t;

			q = pre[p][0], t = lp[q];
			if (t == n) {
				nxt = {u[0] + 1, u[1] + n - 1, q, 1};
			}
			else if (info[q].nxt > s[t + 1] - '0') {
				nxt = {u[0] + 1, u[1] + t, q, u[3]};
			}
			else {
				nxt = {u[0] + 1, u[1] + u[0] + 1, q, u[3]};
			}
			if (nxt[1] <= k && !vis.count(nxt)) {
				ct.push_back({nxt[0], nxt[1], nxt[2], nxt[3], 0, ud});
				vis[nxt] = 1;
				qu.push(ct.size() - 1);
			}

			q = pre[p][1], t = lp[q];
			if (t == n) {
				nxt = {u[0] + 1, u[1] + n - 1, q, 1};
			}
			else if (info[q].nxt > s[t + 1] - '0') {
				nxt = {u[0] + 1, u[1] + t, q, u[3]};
			}
			else {
				nxt = {u[0] + 1, u[1] + u[0] + 1, q, u[3]};
			}
			if (nxt[1] <= k && !vis.count(nxt)) {
				ct.push_back({nxt[0], nxt[1], nxt[2], nxt[3], 1, ud});
				vis[nxt] = 1;
				qu.push(ct.size() - 1);
			}
		}
		cout << "Impossible\n";
	}	
}

int main() {
	assert(freopen("string.in", "r", stdin));
	assert(freopen("string.out", "w", stdout));
	
	cin.tie(0), cout.tie(0);
	ios::sync_with_stdio(0);

	int c, T;
	cin >> c >> T;
	while (T--) {
		cin >> n >> k;
		cin >> s;
		s = " " + s;
		case1::solve();
	}

	return 0;
}