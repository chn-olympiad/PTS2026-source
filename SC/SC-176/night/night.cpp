#include <cstdio>
#include <algorithm>
#include <deque>
typedef long long ll;
const int N = 505;
int test_case, T;
int n, m;
int a[N], b[N];
bool flag = 0;
std::deque<int> qwq;
int stk[N], pstk = 0;
void dfs(int u) {
	if (flag) return;
	if (u > n - m) {
		bool ok = 1;
		for (int i = 1; i <= m; i++)
			ok &= qwq[i - 1] == b[i];
		if (ok) {
			flag = 1;
			puts("Yes");
			if (pstk == 0) putchar('\n');
			for (int i = 1; i <= pstk; i++)
				printf("%d%c", stk[i], " \n"[i == pstk]);
		}
		return ;
	}
	int l1 = qwq.front();
	qwq.pop_front();
	int l2 = qwq.front();
	qwq.pop_front();
	qwq.push_back(l1 ^ l2);
	stk[++pstk] = 1;
	dfs(u + 1);
	pstk--;
	qwq.pop_back();
	qwq.push_front(l2), qwq.push_front(l1);
	int r1 = qwq.back();
	qwq.pop_back();
	int r2 = qwq.back();
	qwq.pop_back();
	qwq.push_front(r1 ^ r2);
	stk[++pstk] = 2;
	dfs(u + 1);
	pstk--;
	qwq.pop_front();
	qwq.push_back(r2), qwq.push_back(r1);
}
int main() {
	//qwq
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &test_case, &T);
	while (T--) {
		scanf("%d%d", &n, &m);
		int sum = 0, sum_b = 0;
		for (int i = 1; i <= n; i++)
			scanf("%d", a + i), sum ^= a[i];
		for (int i = 1; i <= m; i++)
			scanf("%d", b + i), sum_b ^= b[i];
		if (n <= 16 && m <= 16) {
			flag = 0, pstk = 0;
			qwq.clear();
			for (int i = 1; i <= n; i++)
				qwq.push_back(a[i]);
			dfs(1);
			if (!flag) puts("No");
		} else if (m == 1) {
			if (sum == b[1]) {
				puts("Yes");
				if (n - m == 0) putchar('\n');
				else {
					for (int i = 1; i <= n - m; i++)
						printf("1%c", " \n"[i == n - m]);
				}
			} else puts("No");
		} else {
			if (sum != sum_b)
				puts("No");
			else {
				puts("Yes");
				if (n - m == 0) putchar('\n');
				else {
					for (int i = 1; i <= n - m; i++)
						printf("1%c", " \n"[i == n - m]);
				}
			}
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
/*
LHSX 2026 - KaoShengMiHuoXingWeiDaShang:
Pt.1 Day 1 @2026/3/7
- 9:55
I write BF. dfs is so cute.
+ 8pts.
And m = 1 is simple,
+ 4pts.
- 10:15
I can't solve m = 2.
Ahhhhhhh, PeiPao Le..
I got amost no score.
- 11:50
No, I'm wrong, I'm gonna guess, and then go T1.
*/