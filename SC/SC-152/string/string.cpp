
#include <bits/stdc++.h>
using namespace std;

const int N = 2010;
int s[N];
int C, T, n, k;

//s1_3

bool check(int t, int len, int ss) {
//	printf("(%d %d)", t, ss);
	int flag = 0;
	for (int i = 0; i < len - n + 1; ++i) {
		if (((t >> i) & ss) == ss)	flag = 1;
	}
	if (!flag)	return 0;
	int cnt = 0;
	for (int i = 1; i <= len; ++i) {
		for (int j = i; j <= len; ++j) {
			int tmp = (t ^ ((t >> j) << j)) >> (i - 1);
//			if (t == 2 && len == 2 && ss == 1) {
//				printf("(%d %d %d %d %d %d)", t, i, j, tmp << max(0, n - j + i - 1), ss << max(0, j - i + 1 - n), ((tmp << max(0, n - j + i - 1)) < (ss << max(0, j - i + 1 - n))));
//			}
			if (j - i + 1 < n) {
				tmp <<= (n - j + i - 1);
				if (tmp <= ss)	cnt++;	
			}
			if (j - i + 1 == n) {
				cnt += (tmp < ss);
			}
			if (j - i + 1 > n) {
				cnt += (tmp < (ss << (j - i + 1 - n)));
			}
//			cnt += ((tmp << max(0, n - j + i - 1)) < (ss << max(0, j - i + 1 - n)));
		}
	}
//	if (t == 2 && len == 2 && ss == 1) {
//		printf("[%d]", cnt);
//	}
	return cnt == k;
}

void s1_3() {
	int ss = 0;
	for (int i = 1; i <= n; ++i) {
		ss += s[i] * (1 << (n - i));
	}
//	printf("(%d)", ss);
	for (int len = n; len <= 15; ++len) {
		for (int t = 0; t < (1 << len); ++t) {
			if (check(t, len, ss)) {
//				printf("%d %d\n", len, t);
				for (int i = len - 1; i >= 0; --i) {
					printf("%d", (t >> i) & 1);
				}
				printf("\n");
				return ;
			}
		}
	}
	printf("Impossible\n");
}

//s4_6
typedef array<int, 2> pii;
vector<int> ans;
int dp[N][N];
pii to[N][N];
void s4_6() {
	ans.clear();
	int now = 1, sum = 0;
	for (int i = 1; i <= n; ++i) {
		sum += now;
		now = min(now + 1, n - 1);
	}
//	printf("[%d %d]", sum, now);
	if (sum > k) {
		printf("Impossible\n");
		return ;
	}
	for (int i = 0; i <= 2000; ++i) {
		for (int j = 0; j <= 2000; ++j) {
			dp[i][j] = 1e9, to[i][j] = pii({0, 0});
		}
	}
	dp[sum][now] = n;
	for (int i = sum; i <= k; ++i) {
		for (int j = n - 1; j >= 1; --j) {
			if (dp[i][j] == 1e9)	continue;
			dp[i + j][min(j + 1, n - 1)] = min(dp[i + j][min(j + 1, n - 1)], dp[i][j] + 1);
			if (dp[i + j][min(j + 1, n - 1)] == dp[i][j] + 1)	to[i + j][min(j + 1, n - 1)] = pii({i, j});
			dp[i][1] = min(dp[i][1], dp[i][j] + 1);
			if (dp[i][1] == dp[i][j] + 1)	to[i][1] = pii({i, j});
		}
	}
	pii op({k, 0});
	dp[op[0]][op[1]] = 1e9;
	for (int i = 1; i < n; ++i) {
		if (dp[k][i] < dp[op[0]][op[1]])	op[1] = i;  
	}
	while (!(op[0] == sum && op[1] == now)) {
//		printf("[%d %d %d]", dp[op[0]][op[1]], op[0], op[1]);
		pii nxt = to[op[0]][op[1]];
		if (nxt[0] == 0 && nxt[1] == 0)	{
			printf("Impossible\n");
			return ;
		}
		if (op[0] == nxt[0])	ans.push_back(1);
		else	ans.push_back(0);
		op = to[op[0]][op[1]];
	}
	for (int i = 1; i <= n; ++i)	ans.push_back(0);
	reverse(ans.begin(), ans.end());
	for (int u : ans) {
		printf("%d", u);
	}
	printf("\n");
}

int main() {
	freopen("string.in", "r" , stdin);
	freopen("string.out", "w" , stdout);
	scanf("%d%d", &C, &T);
	while (T--) {
		scanf("%d%d", &n, &k);
		for (int i = 1; i <= n; ++i) {
			scanf("%1d", &s[i]);
		}
//		s4_6();
		if (C <= 3)	s1_3();
		else if (4 <= C && C <= 6)	s4_6();
		else s1_3();
	}
	return 0;
}
/*
24:011000 12:1100
(24 1 1 0 12)(24 1 2 0 12)(24 1 3 0 12)(24 1 4 8 12)(24 1 5 24 12)(24 1 6 24 12)(24 2 2 0 12)(24 2 3 0 12)
(24 2 4 4 12)(24 2 5 12 12)*(24 2 6 12 12)*(24 3 3 0 12)(24 3 4 2 12)(24 3 5 6 12)(24 3 6 6 12)(24 4 4 1 12)
(24 4 5 3 12)(24 4 6 3 12)(24 5 5 1 12)(24 5 6 1 12)(24 6 6 0 12)[17]

(24 1 1 0 12)(24 1 2 0 12)(24 1 3 0 12)(24 1 4 8 12)(24 1 5 24 24)(24 1 6 24 48)(24 2 2 0 12)(24 2 3 0 12)
(24 2 4 8 12)(24 2 5 12 12)(24 2 6 12 24)(24 3 3 0 12)(24 3 4 8 12)(24 3 5 12 12)(24 3 6 6 12)(24 4 4 8 12)
(24 4 5 12 12)(24 4 6 6 12)(24 5 5 8 12)(24 5 6 4 12)(24 6 6 0 12)[17]

(24 1 1 0 12 1)(24 1 2 0 12 1)(24 1 3 0 12 1)(24 1 4 8 12 1)(24 1 5 24 24 0)(24 1 6 24 48 1)(24 2 2 0 12 1)
(24 2 3 0 12 1)(24 2 4 8 12 1)(24 2 5 12 12 0)(24 2 6 12 24 1)(24 3 3 0 12 1)(24 3 4 8 12 1)(24 3 5 12 12 0)
(24 3 6 6 12 1)(24 4 4 8 12 1)(24 4 5 12 12 0)(24 4 6 6 12 1)(24 5 5 8 12 1)(24 5 6 4 12 1)(24 6 6 0 12 1)[17]


*/