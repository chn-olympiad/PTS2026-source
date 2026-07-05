#include <bits/stdc++.h>
using namespace std;
int c, T, n, k, op[205], cur[16];
void solveA() {
	for(int i = n; i <= 15; ++i) {
		for(int j = 0; j < (1 << i) - 1; ++j) {
			int ff = 0;
			for(int p = 1; p <= i; ++p) {
				if(j & (1 << (p - 1))) {
					cur[p] = 1;
				}
				else {
					cur[p] = 0;
				}
			}
			for(int p = 1; p <= i - n + 1; ++p) {
				int fg = 0;
				for(int q = 1; q <= n; ++q) {
					if(cur[p + q - 1] != op[q]) {
						fg = 1;
						break;
					}
				}
				if(fg == 0) {
					ff = 1;
					break;
				}
			}
			if(ff == 0) {
				continue;
			}
			int cnt = 0;
			for(int l = 1; l <= i; ++l) {
				for(int r = l; r <= i; ++r) {
					int fg = 0;
					for(int p = l; p <= r; ++p) {
						int q = p - l + 1;
						if(q > n) {
							fg = -1;
							break;
						}
						if(cur[p] < op[q]) {
							fg = 1;
							break;
						}
						if(cur[p] > op[q]) {
							fg = -1;
							break;
						}
					}
					if(r - l + 1 < n && fg == 0) {
						fg = 1;
					}
					if(fg == 1) {
						++cnt;
					}
				}
			}
			if(cnt == k) {
				for(int j = 1; j <= i; ++j) {
					cout << cur[j];
				}
				cout << endl;
				return;
			}
		}
	}
	cout << "Impossible" << endl;
}
int giv[3005], dp[3005][2];
void solveB() {
	int J = 0;
	memset(giv, 0, sizeof giv);
	memset(dp, 0, sizeof dp);
	for(int i = 1; i <= 3000; ++i) {
		for(int j = 1; j <= n - 1; ++j) {
			giv[i] += max(0, i - j + 1);
		}
		J += (giv[i] > 0);
		if(giv[i] > k) {
			break;
		}
	}
	if(!J) {
		cout << "Impossible" << endl;
		return;
	}
	for(int i = 1; i <= k; ++i) {
		dp[i][0] = 100000000;
		for(int j = 1; j <= 3000; ++j) {
			if(giv[j] > i) {
				break;
			}
			if(giv[j] == i) {
				if(dp[i][0] >= j + 1) {
					dp[i][0] = j + 1;
					dp[i][1] = j;
				}
			}
			else {
				if(dp[i - giv[j]][1] && dp[i][0] >= j + 1 + dp[i - giv[j]][0]) {
					dp[i][0] = j + 1 + dp[i - giv[j]][0];
					dp[i][1] = j;
				}
			}
		}
	}
	if(dp[k][1] == 0 || dp[k][1] < n) {
		cout << "Impossible" << endl;
		return;
	}
	int cur = k;
	while(cur) {
		for(int i = 1; i <= dp[cur][1]; ++i) cout << 0;
		cur -= giv[dp[cur][1]];
		if(cur) cout << 1;
	}
	cout << endl;
}
void solveC() {
	int J = 0;
	memset(dp, 0, sizeof dp);
	while(J * (J + 1) / 2 <= k) {
		++J;
	}
	k = J * (J + 1) / 2 - k;
	for(int i = 1; i <= k; ++i) {
		dp[i][0] = 10000000;
		for(int j = n; j <= J; ++j) {
			int pWp = (j - n + 1) * (j - n + 2) / 2;
			if(pWp > i) {
				break;
			}
			int rem = (i - pWp) / (j - n + 1);
			int remm = i - pWp - rem * (j - n + 1);
			if(remm == 0) {
				if(dp[i][0] >= rem + j) {
					dp[i][0] = rem + j;
					dp[i][1] = j;
				}
			}
			else {
				if(dp[i][0] >= rem + j && dp[remm][1] && dp[remm][0] <= rem - 1) {
					dp[i][0] = rem + j;
					dp[i][1] = j;
				}
			}
		}
	}
	if(dp[k][1] == 0 || dp[k][0] > J) {
		cout << "Impossible" << endl;
		return;
	}
	int cur = k, rem = J;
	while(cur) {
		// cerr << cur << ":";
		int usd = dp[cur][0];
		for(int i = 1; i <= rem - usd; ++i) cout << 0;
		int qWq = dp[cur][1];
		for(int i = 1; i <= qWq; ++i) cout << 1;
		rem = usd - qWq;
		cur = (cur - (qWq - n + 1) * (qWq - n + 2) / 2) % (qWq - n + 1);
	}
	for(int i = 1; i <= rem; ++i) cout << 0;
	cout << endl;
}
int Giv[405][405], Dp[2005][3];
void solveD() {
	memset(Dp, 0, sizeof Dp);
	int a = 0;
	for(int i = 1; i <= n; ++i) {
		a += (op[i] == 0);
	}
	int b = n - a;
	for(int i = 0; i <= 400; ++i) {
		for(int j = 0; j <= 400; ++j) {
			Giv[i][j] = max(0, i - a + 1) * max(1, i - a + 2) / 2 + (i - a) * j + min(i, a - 1) * i - min(i, a - 1) * (min(i, a - 1) - 1) / 2 + (i >= a) * min(j, b - 1);
		}
	}
	for(int i = 1; i <= k; ++i) {
		Dp[i][0] = 10000000;
		for(int j = ((i == k) ? a : 1); j <= 400; ++j) {
			for(int l = ((i == k) ? b : 1); l <= 400; ++l) {
				if(Giv[j][l] > i) {
					break;
				}
				int rem = i - Giv[j][l];
				if(i <= a) {
					if(i == Giv[j][l]) {
						if(Dp[i][0] >= j + l) {
							Dp[i][0] = j + l;
							Dp[i][1] = j;
							Dp[i][2] = l;
						}
					}
					else {
						if(Dp[i][0] >= j + l + Dp[rem][0]) {
							Dp[i][0] = j + l + Dp[rem][0];
							Dp[i][1] = j;
							Dp[i][2] = l;
						}
					}
					continue;
				}
				int pWp = rem / (j - a);
				int remm = rem - (j - a) * pWp;
				if(remm == 0) {
					if(Dp[i][0] >= j + l + pWp) {
						Dp[i][0] = j + l + pWp;
						Dp[i][1] = j;
						Dp[i][2] = l;
					}
				}
				else {
					if(Dp[i][0] >= j + l + pWp && Dp[remm][0] == pWp) {
						Dp[i][0] = j + l + pWp;
						Dp[i][1] = j;
						Dp[i][2] = l;
					}
				}
			}
		}
	}
	if(Dp[k][1] == 0) {
		cout << "Impossible" << endl;
		return;
	}
	int cur = k;
	while(cur) {
		for(int i = 1; i <= Dp[cur][1]; ++i) {
			cout << 0;
		}
		for(int i = 1; i <= Dp[cur][2]; ++i) {
			cout << 1;
		}
		cur = (cur - Giv[Dp[cur][1]][Dp[cur][2]]);
		if(Dp[cur][1] > a) {
			cur %= (Dp[cur][1] - a);
		}
	}
}
void solve() {

}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	while(T--) {
		cin >> n >> k;
		char ch;
		for(int i = 1; i <= n; ++i) {
			cin >> ch;
			op[i] = ch - '0';
		}
		if(c <= 3) {
			solveA();
		}
		else if(c <= 6) {
			solveB();
		}
		else if(c <= 9) {
			solveC();
		}
		else if(c <= 12) {
			solveD();
		}
		else {
			solve();
		}
	}
}