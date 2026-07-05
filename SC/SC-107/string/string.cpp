#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <vector>
#include <set>
#include <map>
#include <queue>

#define FILENAME "string"
//#define freopen


/*
Here's today's poem:

Curras mecum in silvam obscuram!
Insectis vexantibus tamen ibimus;
Venis fluentibus toxicis tamen ibimus;
Nesciamus ubi adveniamus, tamen ibimus.
Cur? Anima programmae habitat.
*/
int qread() {
	int val = 0; char c; int flag = 1;
	while (isspace(c = getchar()));
	if (c == '-') {
		flag = -1;
		c = getchar();
	}
	do val = (val << 1) + (val << 3) + (c - '0');
	while (isdigit(c = getchar()));
	return val * flag;
}
char qbuf[100];
void qwrite(int val) {
	if (val < 0) {
		putchar('-');
		val = -val;
	}
	if (val < 10) {
		putchar('0' + val);
		return;
	}
	int n = 0;
	do {
		int d = val / 10;
		qbuf[n++] = val - (d << 1) - (d << 3) + '0';
		val = d;
	} while (val);
	while (n--) {
		putchar(qbuf[n]);
	}
}
inline bool checkchar(char c) {
	return isspace(c) || c == EOF;
}
int readstr(char *s) {
	int n = 0; char c;
	while (isspace(c = getchar()));
	do s[n++] = c; while (!checkchar(c = getchar()));
	return n;
}

#define MAXN (200+4)

int n, k;
char s[MAXN];

namespace solve1 {

char a[MAXN];
bool testa(int i) {
	int cnt = 0, has = 0;
	for (int l = 0; l < i; ++l) {
		bool eq = l < i - n + 1;
		int rt = std::min(l + n, i);
		for (int r = l; r < rt; ++r) {
			if (a[r] < s[r - l]) {
				cnt += i - r;
				eq = false;
				break;
			}
			if (a[r] > s[r - l]) {
				eq = false;
				break;
			}
			++cnt;
		}
		if (eq) {
			has = 1;
			--cnt;
		}
	}
//	printf("For %s, cnt = %d, has = %d\n", a, cnt, has);
	return has && cnt == k;
}
int tot;
bool dfs(int i) {
	if (i == tot) {
//		a[i] = '\0';
//		printf("%s(%d)\n", a, i);
//		system("pause");
		return testa(i);
	}
	a[i] = '0';
	if (dfs(i + 1)) return true;
	a[i] = '1';
	if (dfs(i + 1)) return true;
	return false;
}

void work() {
	int ans = -1;
	for (tot = n; tot <= 15; ++tot) {
		if (dfs(0)) {
			ans = tot;
			break;
		}
	}
	if (ans == -1) {
		puts("Impossible");
	} else {
		for (int i = 0; i < ans; ++i) {
			putchar(a[i]);
		}
		putchar('\n');
	}
}	

} // namespace solve1

namespace solve2 {
	char ans[100000];
	void work() {
		int least = n * n - 1;
//		printf("least = %d\n", least);
		if (k < least || n == 1) {
			puts("Impossible");
			return;
		}
		int al = 0;
		bool incipe = true;
		while (k) {
			int nxt = 0;
			int l;
			for (l = 1;; ++l) {
				int cnt;
				if (l + 1 >= n) {
					cnt = (l + 1 - n + 1) * n + (n - 1) * (n - 1);
				} else {
					cnt = (l + 1) * (l + 1);
				}
				if (cnt > k) {
					break;
				}
			}
			int cnt = l * l;
			if (l >= n) {
				cnt = (l - n + 1) * (n - 1) + (n - 1) * (n - 1);
			}
			k -= cnt;
			if (!incipe) {
				ans[al++] = '1';
			}
			incipe = false;
			for (int i = 0; i < l; ++i) {
				ans[al++] = '0';
			}
			
		}
		ans[al] = '\0';
		puts(ans);
	}
} // namespace solve2


signed main() {
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);
	
	int C = qread(), T = qread();
	while (T--) {
		n = qread();
		k = qread();
		readstr(s);
		if (C <= 3) solve1::work();
		else if (C <= 6) solve2::work();
		else puts("Impossible");
	}
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}