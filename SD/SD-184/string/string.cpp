#include <bits/stdc++.h>

using namespace std;

int n, k;

namespace BF {
	string str;
	void mian() {
		cin >> n >> k;
		cin >> str;
		
		for (int m = n; m <= 15; ++ m ) {
			for (int t = 0; t < 1 << m; ++ t ) {
				bool flg = false;
				for (int i = 0; i + n - 1 < m; ++ i ) {
					bool ok = true;
					for (int j = 0; j < n; ++ j ) ok &= (t >> i + j & 1) == str[j] - '0';
					flg |= ok;
				}
				if (!flg) continue;
				
				int cnt = 0;
				for (int l = 0; l < m; ++ l )
					for (int r = l; r < m; ++ r ) {
						string p = "";
						for (int i = l; i <= r; ++ i ) p += char((t >> i & 1) + '0');
						cnt += p < str;
					}
				if (cnt == k) {
					for (int i = 0; i < m; ++ i ) cout << (t >> i & 1);
					cout << '\n';
					return;
				}
			}
		}
		
		cout << "Impossible\n";
	}
}

namespace BBB {
	const int N = 1e5 + 10;
	int n, k;
	string s;
	int f[2010][2];		// 目前用了若干个 0 连续段，总代价为 j，是否有至少一个长度 >= n，总长度最短是多少 
	pair<int, int> prv[2010][2];
	int h[2010];
	
	bool chk(int &x, int y) {
		if (y < x) {
			x = y;
			return true;
		}
		return false;
	}
	
	void mian() {
		cin >> n >> k >> s;
		assert(*max_element(s.begin(), s.end()) == '0');
		
		int m;
		for (int i = 1; i <= 2000; ++ i ) {
			h[i] = 0;
			for (int j = 1; j <= i; ++ j ) h[i] += min(i, j + n - 2) - j + 1;
			if (h[i] <= k) {
				m = i;
			} else break;
		}
		
		memset(f, 0x3f, sizeof f);
		for (int i = m; i; -- i ) {
			f[h[i]][i >= n] = i;
			prv[h[i]][i >= n] = {i, 0};
		}
		for (int i = 1; i <= 2000; ++ i ) {
			for (int j = k; j; -- j ) {
				for (int p = 1; p <= m; ++ p ) if (j + h[p] <= k)
					for (int o : {0, 1}) {
						if (chk(f[j + h[p]][o || p >= n], f[j][o] + p + 1)) {
							prv[j + h[p]][o || p >= n] = {p, o};
						}
					}
			}
			if (f[k][1] <= 1e9) {
				break;
			}
		}
		
		if (f[k][1] <= 1e9) {
			int cur = k, o = 1;
			vector<int> res;
			while (cur) {
				int len = prv[cur][o].first;
				int oo = prv[cur][o].second;
				res.push_back(len);
				cur -= h[len], o = oo;
			}
			reverse(res.begin(), res.end());
			for (int i = 0; i < res[0]; ++ i ) cout << 0;
			for (int i = 1; i < res.size(); ++ i ) {
				cout << 1;
				for (int j = 0; j < res[i]; ++ j ) cout << 0;
			}
			cout << '\n';
		} else {
			cout << "Impossible\n";
		}
	}
}

//namespace AC {
//	// 我的字典序严格 <= t
//	// 等价于，我和t有一段前缀相同，且t的下一位是1，而我是0
//	// 考虑把这些前缀拿出来建AC自动机
//	// 当然还有一个本身
//	// 每出现一次模式串，它的结尾到n都是一个不合法的
//	
//	const int N = 1e6 + 10;
//	
//	int n, k, idx;
//	int s[210];
//	int cnt[N], tr[N][2], fail[N];
//	bool ok[N];		// 这个点是不是整个串 
//	int q[N], hh, tt;
//	
//	void build() {
//		hh = 0, tt = -1;
//		if (tr[0][0]) q[ ++ tt] = tr[0][0];
//		if (tr[0][1]) q[ ++ tt] = tr[0][1];
//		while (hh <= tt) {
//			int u = q[hh ++ ];
//			for (int i = 0; i < 2; ++ i ) {
//				if (tr[u][i]) {
//					fail[tr[u][i]] = tr[fail[u]][i];
//					q[ ++ tt] = tr[u][i];
//				} else {
//					tr[u][i] = tr[fail[u]][i];
//				}
//			}
//		}
//	}
//	
//	bool f[45][105][45][505][2];
//	int prv[45][105][45][505][2];
//	
//	void mian() {
//		cin >> n >> k;
//		
//		memset(tr, 0, sizeof tr);
//		idx = 0;
//		memset(fail, 0, sizeof fail);
//		memset(cnt, 0, sizeof cnt);
//		memset(ok, 0, sizeof ok);
//		for (int i = 1; i <= n; ++ i ) {
//			char c;
//			cin >> c;
//			s[i] = c - '0';
//			if (s[i]) {
//				int p = 0;
//				for (int j = 1; j <= i; ++ j ) {
//					int w = j == i ? 0 : s[j];
//					if (!tr[p][w]) tr[p][w] = ++ idx;
//					p = tr[p][w];
//				}
//				cnt[p] ++ ;
//			}
//		}
//		
//		int p = 0;
//		for (int j = 1; j <= n; ++ j ) {
//			int w = s[j];
//			if (!tr[p][w]) tr[p][w] = ++ idx;
//			p = tr[p][w];
//		}
//		ok[p] = true;
//		build();
//		
//		for (int i = 1; i <= tt; ++ i ) {
//			cnt[q[i]] += cnt[fail[q[i]]];
//			ok[q[i]] |= ok[fail[q[i]]];
//		}
//		
//		memset(f, 0, sizeof f);
//		memset(prv, 0, sizeof prv);
//		f[0][0][0][0][0] = 1;
//		for (int i = 1; i <= 44; ++ i ) {
//			for (int u = 0; u <= idx; ++ u )
//				for (int j = 0; j <= 40; ++ j ) {
//					if (f[i][u][j][k][1]) {
//						string res = "";
//						int v = u, o = 1;
//						while (i) {
//							v = u;
//							u = prv[i][u][j][k][o];
//							i --, j -= cnt[v], k -= j + cnt[v];
//							if (ok[v]) o = 0;
//							
//							if (tr[u][0] == v) res += '0';
//							else res += '1';
//						}
//						reverse(res.begin(), res.end());
//						cout << res << '\n';
//						return;
//					}
//					for (int s = 0; s < k; ++ s )
//						for (int o = 0; o < 2; ++ o ) if (f[i - 1][u][j][s][o])
//							for (int v : {tr[u][0], tr[u][1]}) {
//								f[i][v][j + cnt[v]][s + j + cnt[v]][o | ok[v]] = true;
//								f[i][v][j + cnt[v]][s + j + cnt[v]][0] = true;
//								prv[i][v][j + cnt[v]][s + j + cnt[v]][o | ok[v]] = u;
//								prv[i][v][j + cnt[v]][s + j + cnt[v]][0] = u;
//							}
//				}
//		}
//		
//		cout << "Impossible\n";
//	}
//}

signed main() {
//	freopen("string5.ans", "r", stdin);
//	for (int i = 0; i < 5; ++ i ) {
//		string s;
//		cin >> s;
//		cout << s.size() << '\n';
//	}
//	return 0;
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int _, T;
	cin >> _ >> T;
	while (T -- ) {
		if (_ <= 3) BF::mian();
		else BBB::mian();
//		else AC::mian();
	}
	return 0;
}
