#include <bits/stdc++.h>

using namespace std;

using ll = long long;

namespace PTqwq {
	
int readqwq() {
	int x = 0;
	bool f = false;
	char c = getchar();
	for (; c < '0' || c > '9'; c = getchar()) f |= (c == '-');
	for (; c >= '0' && c <= '9'; c = getchar()) x = (x << 1) + (x << 3) + (c - '0');
	if (f) {
		x = -x;
	}
	return x;
}

ll readllqwq() {
	ll x = 0;
	bool f = false;
	char c = getchar();
	for (; c < '0' || c > '9'; c = getchar()) f |= (c == '-');
	for (; c >= '0' && c <= '9'; c = getchar()) x = (x << 1) + (x << 3) + (c - '0');
	if (f) {
		x = -x;
	}
	return x;
}

int n, k, a[301], b[301];
char s[301];

namespace Subtask1 {
	bool chk(int x, int y) {
		bool cur1 = false;
		for (int i = 1; i + x - 1 <= y; ++ i) {
			bool curo = true;
			for (int j = 0; j < x; ++ j) {
				curo &= (a[j + 1] == b[i + j]);
			}
			cur1 |= curo;
		}
		if (!cur1) {
			return false;
		}
		int ans = 0;
		for (int i = 1; i <= y; ++ i) {
			bool cur = false;
			for (int j = i; j <= y; ++ j) {
				if (j - i + 1 <= x && !cur) {
					if (a[j - i + 1] < b[j]) {
						break;
					}
					if (a[j - i + 1] > b[j]) {
						cur = true;
					}
				}
				if (cur) {
					ans ++;
				} else if (j - i + 1 < x) {
					ans ++;
				}
			}
		}
		if (ans == k) {
			return true;
		} else {
			return false;
		}
	}
	void slvQry() {
		for (int i = 1; i <= 16; ++ i) {
			for (int j = 0; j < (1 << i); ++ j) {
				for (int u = 0; u < i; ++ u) {
					b[u + 1] = ((j >> u) & 1);
				}
				if (chk(n, i)) {
					for (int u = 1; u <= i; ++ u) {
						printf("%d", b[u]);
					}
					printf("\n");
					return;
				}
			}
		}
		printf("Impossible\n");
	}
}

const int infI = 1e8;

namespace Subtask2 {
	int curl[2048], f[2048][2048], g[2048][2048];
	void slvQry() {
		curl[0] = 0;
		for (int i = 1; i <= k + 1; ++ i) {
			curl[i] = curl[i - 1] + min(i, n - 1);
		}
		for (int i = 0; i <= k + 1; ++ i) {
			for (int j = 0; j <= k + 1; ++ j) {
				f[i][j] = infI;
				g[i][j] = infI;
			}
		}
		f[0][0] = 0;
		g[0][0] = 0;
		for (int i = 0; i < k + 1; ++ i) {
			for (int j = 0; j <= k; ++ j) {
				if (f[i][j] != infI) {
					for (int x = 1; x <= n && curl[x] + j <= k; ++ x) {
						int nxtdp = f[i][j] + x + 1;
						if (f[i + 1][curl[x] + j] > nxtdp) {
							f[i + 1][curl[x] + j] = nxtdp;
							g[i + 1][curl[x] + j] = x;
						}
					}
				}
			}
		}
		int ans = infI;
		for (int i = n; i <= k + 1 && curl[i] <= k; ++ i) {
			for (int x = 0; x <= k + 1; ++ x) {
				ans = min(ans, f[x][k - curl[i]] + i);
			}
		}
		if (ans != infI) {
			for (int i = n; i <= k + 1 && curl[i] <= k; ++ i) {
				for (int x = 0; x <= k + 1; ++ x) {
					if (ans == f[x][k - curl[i]] + i) {
						vector<int> res;
						res.push_back(i);
						int u = x, v = k - curl[i];
						while (u > 0) {
							res.push_back(g[u][v]);
							v -= curl[g[u][v]]; u --;
						}
						sort(res.begin(), res.end());
						reverse(res.begin(), res.end());
						int siz = res.size();
						for (int y = 0; y < siz; ++ y) {
							for (int z = 1; z <= res[y]; ++ z) {
								printf("0");
							}
							if (y + 1 < siz) {
								printf("1");
							}
						}
						printf("\n");
						return;
					}
				}
			}
			return;
		}
		printf("Impossible\n");
	}
}

namespace Subtask3 {
	short curlst[2520][2020][2][55];
	ll dp[2520][2020][2];
	ll cur2[2520][2020][2];
	void updchg(int x, int y, int z, int w, int o) {
		if (cur2[x][y][z] & (1ll << w)) {
			cur2[x][y][z] ^= (1ll << w);
		}
		if (o == 0) {
			return;
		}
		cur2[x][y][z] |= (1ll << w);
	} 
	void slvQry() {
		int curU = max(2200, k + 1);
		for (int i = 0; i <= curU; ++ i) {
			for (int j = 0; j <= k + 1; ++ j) {
				dp[i][j][0] = 0;
				dp[i][j][1] = 0;
				cur2[i][j][0] = 0;
				cur2[i][j][1] = 0;
			}
		}
		dp[0][0][0] = 1;
		for (int i = 0; i < curU; ++ i) {
			for (int j = 0; j <= k; ++ j) {
				for (int v = 0; v < 2; ++ v) {
					for (int x = 0; x <= n; ++ x) {
						if (dp[i][j][v] & (1ll << x)) {
							int nxtg = 0, nxtv = v;
							if (j + i + 1 <= k) {
								dp[i + 1][j + i + 1][nxtv] |= (1ll << nxtg);
								curlst[i + 1][j + i + 1][nxtv][nxtg] = x * 2 + v;
								updchg(i + 1, j + i + 1, nxtv, nxtg, 0);
							}
							nxtg = min(x + 1, n);
							if (nxtg >= n) {
								nxtv = 1;
								if (j + n - 1 <= k) {
									dp[i + 1][j + n - 1][nxtv] |= (1ll << nxtg);
									curlst[i + 1][j + n - 1][nxtv][nxtg] = x * 2 + v;
									updchg(i + 1, j + n - 1, nxtv, nxtg, 1);
								}
							} else {
								if (j + i + 1 <= k) {
									dp[i + 1][j + i + 1][nxtv] |= (1ll << nxtg);
									curlst[i + 1][j + i + 1][nxtv][nxtg] = x * 2 + v;
									updchg(i + 1, j + i + 1, nxtv, nxtg, 1);
								}
							}
						}
					}	
				}
			}
			for (int x = 0; x <= n; ++ x) {
				if (dp[i + 1][k][1] & (1ll << x)) {
					int curi = i + 1, curk = k, curop = 1, curqwq = x;
					while (curi > 0) {
						if (cur2[curi][curk][curop] & (1ll << curqwq)) {
							printf("1");
						} else {
							printf("0");
						}
						int nxtqwq = curi;
						if (curqwq >= n) {
							nxtqwq = n - 1;
						}
						
						int nxtop = curlst[curi][curk][curop][curqwq] % 2;
						int nxtk = curlst[curi][curk][curop][curqwq] / 2;
						curk -= nxtqwq;
						curqwq = nxtk;
						curop = nxtop;
						curi --;
					}
					printf("\n");
					return;
				}
			}
		}
		printf("Impossible\n");
	}
}

void solveQ(int curI) {
	n = readqwq();
	k = readqwq();
	scanf("%s", s + 1);
	for (int i = 1; i <= n; ++ i) {
		a[i] = s[i] - '0';
	}
	if (curI <= 3) {
		Subtask1::slvQry();
		return;
	}
	if (curI <= 6) {
		Subtask2::slvQry();
		return;
	}
	if (curI <= 9) {
		Subtask3::slvQry();
		return;
	}
}

void Solve() {
	int curC = readqwq();
	int T = readqwq();
	for (int i = 1; i <= T; ++ i) {
		solveQ(curC);
	}
}
	
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	PTqwq::Solve();
	
	return 0;
}
