#include <bits/stdc++.h>
#define INF 0x3f3f3f3f
#define INF_LL 0x3f3f3f3f3f3f3f3f
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2000 + 5;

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

	int f[N][N][2], g[N][N][2];

	int getpre(node x, int c) {
		x.pf(c);
		// cout << x.msk << ' ' << x.len << ' ' << x.nxt << ' ' << c << '\n';
		while (!id.count(x)) {
			assert(x.len >= 0);
			x.jp();
		}
		// cout << x.msk << ' ' << x.len << ' ' << x.nxt << "\n\n";
		return id[x];
	}

	void solve() {

		id.clear();
		tot = 0;
		memset(f, 0, sizeof(f));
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
				// cerr << l << ' ' << r << ' ' << cur.msk << ' ' << cur.len << ' ' << cur.nxt << '\n';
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

		f[0][0][0] = 1;
		for (int i = 1; i <= 100; ++i) {
			for (int j = 0; j <= k; ++j) {
				for (int p = 0, q, t; p <= tot; ++p) {
					for (int ok : {0, 1}) {
						if (!f[j][p][ok]) {
							continue;
						}
						// cout << p << ' ' << info[p].msk << ' ' << info[p].len << ' ' << info[p].nxt << '\n';
						q = pre[p][0];
						t = lp[q];
						if (t == n) {
							if (j + n - 1 <= k) {
								g[j + n - 1][q][ok | 1] = 1;
							}
						}
						else if (info[q].nxt > s[t + 1] - '0') {
							if (j + t <= k) {
								g[j + t][q][ok] = 1;
							}
						}
						else {
							if (j + i <= k) {
								g[j + i][q][ok] = 1;
							}
						}

						q = pre[p][1];
						t = lp[q];
						if (t == n) {
							if (j + n - 1 <= k) {
								g[j + n - 1][q][ok | 1] = 1;
							}
						}
						else if (info[q].nxt > s[t + 1] - '0') {
							if (j + t <= k) {
								g[j + t][q][ok] = 1;
							}
						}
						else {
							if (j + i <= k) {
								g[j + i][q][ok] = 1;
							}
						}
					}
				}
			}
			for (int j = 0; j <= k; ++j) {
				for (int p = 0; p <= tot; ++p) {
					for (int ok : {0, 1}) {
						f[j][p][ok] = g[j][p][ok];
						if (f[j][p][ok]) {
							cout << i << ' ' << j << ' ' << p << ' ' << ok << '\n';
						}
						g[j][p][ok] = 0;
					}
				}
			}
			for (int p = 0; p <= tot; ++p) {
				if (f[k][p][1]) {
					cout << i << '\n';
					return ;
				}
			}
		}
		cout << "-1\n";
	}	
}
namespace case2 {
	const int M = 50 + 5;
	array<int, 4> fr[N][M][2];
	int len[N][M][2];
	void solve() {
		memset(len, -1, sizeof(len));
		queue<array<int, 3>> qu;
		qu.push({0, 0, 0});
		while (!qu.empty()) {
			int uk = qu.front()[0], un = qu.front()[1], uo = qu.front()[2]; qu.pop();

			// cout << uk << ' ' << un << ' ' << uo << "===\n";
			if (uk == k && uo) {
				while (uk || un || uo) {
					array<int, 4> tmp = fr[uk][un][uo];
					cout << tmp[3];
					uk = tmp[0], un = tmp[1], uo = tmp[2];
				}
				cout << '\n';
				return ;
			}

			int vk, vn, vo;

			vn = min(n - 1, un + 1), vk = uk + vn, vo = uo | (un == n - 1);
			if (len[vk][vn][vo] == -1) {
				// cout << vk << ' ' << vn << ' ' << vo << "---\n";
				len[vk][vn][vo] = len[uk][un][vo] + 1;
				fr[vk][vn][vo] = {uk, un, uo, 0};
				qu.push({vk, vn, vo});
			}
			vn = 0, vk = uk, vo = uo;
			if (len[vk][vn][vo] == -1) {
				len[vk][vn][vo] = len[uk][un][vo] + 1;
				fr[vk][vn][vo] = {uk, un, uo, 1};
				qu.push({vk, vn, vo});
			}
		}
		cout << "Impossible\n";
	}
}

namespace case3 {
	const int H = 15;
	int a[N];
	bool chk(int msk, int len) {
		for (int i = 0; i < len; ++i) {
			a[i + 1] = (msk >> i) & 1;
			// cout << a[i + 1] << ' ';
		}
		// cout << '\n';
		int res = 0, fg = 0;;
		for (int l = 1; l <= len; ++l) {
			for (int r = l; r <= len; ++r) {
				int flg = 0;
				for (int i = 1; i <= min(n, r - l + 1); ++i) {
					if (a[i + l - 1] < s[i] - '0') {
						flg = 1;
						break;
					}
					else if (a[i + l - 1] > s[i] - '0') {
						flg = -1;
						break;
					}
				}
				if (flg == 1) {
					++res;
				}
				else if (flg == 0) {
					if (r - l + 1 < n) {
						++res;
					}
					else if (r - l + 1 == n) {
						fg = 1;
					}
				}
			}
		}
		return (res == k && fg);
	}
	void solve() {
		for (int i = n; i <= H; ++i) {
			for (int msk = 0; msk < (1 << i); ++msk) {
				if (chk(msk, i)) {
					for (int j = 0; j < i; ++j) {
						cout << ((msk >> j) & 1);
					}
					cout << '\n';
					return ;
				}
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
		bool f0 = 1;
		for (int i = 1; i <= n; ++i) {
			f0 &= (s[i] == '0');
		}
		if (f0) {
			case2::solve();
		}
		else {
			case3::solve();
		}
	}

	return 0;
}