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

int n, m, dp[301][301];
ll a[301], b[301], preA[301];
deque<ll> Q;

void solveQ(int curI) {
	n = readqwq();
	m = readqwq();
	for (int i = 1; i <= n; ++ i) {
		a[i] = readllqwq();
	}
	for (int i = 1; i <= m; ++ i) {
		b[i] = readllqwq();
	}
	if (n == m) {
		int curo = 1;
		for (int i = 1; i <= n; ++ i) {
			if (a[i] != b[i]) curo = 0;
		}
		if (curo == 0) {
			printf("No\n");
			return;
		}
		printf("Yes\n");
		printf("\n");
		return;
	}
	int cntM = n - m;
	if (curI <= 2) {
		for (int i = 0; i < (1 << cntM); ++ i) {
			while (!Q.empty()) {
				Q.pop_back();
			}
			for (int j = 1; j <= n; ++ j) {
				Q.push_back(a[j]);
			}
			for (int j = 0; j < cntM; ++ j) {
				if (!((i >> j) & 1)) {
					ll u = Q.front(); Q.pop_front();
					ll v = Q.front(); Q.pop_front();
					Q.push_back(u ^ v);
				} else {
					ll u = Q.back(); Q.pop_back();
					ll v = Q.back(); Q.pop_back();
					Q.push_front(u ^ v);
				}
			}
			bool curo = true;
			for (int j = 1; j <= m; ++ j) {
				if (Q.empty()) {
					curo = false;
					break;
				}
				if (Q.front() != b[j]) {
					curo = false;
					break;
				}
				Q.pop_front();
			}
			if (!Q.empty()) {
				curo = false;
			}
			if (curo) {
				printf("Yes\n");
				for (int x = 1; x <= cntM; ++ x) {
					int curx = 1;
					if ((i << 1) & (1 << x)) {
						curx = 2;
					}
					printf("%d%c", curx, x == cntM ? '\n' : ' ');
				}
				return;
			}
		}
		printf("No\n");
		return;
	}
	ll x = 0, y = 0;
	for (int i = 1; i <= n; ++ i) {
		x ^= a[i];
	}
	for (int i = 1; i <= m; ++ i) {
		y ^= b[i];
	}
	if (x != y) {
		printf("No\n");
		return;
	}
	printf("Yes\n");
	int cur1 = 1;
	for (int i = 1; i <= cntM; ++ i) {
		printf("%d%c", cur1, i == cntM ? '\n' : ' ');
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
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	PTqwq::Solve();
	
	return 0;
}
