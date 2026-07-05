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

#define FILENAME "night"
//#define freopen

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

#define MAXN (250+4)

int n, m, ops;
typedef std::deque<int> Q;
Q fr, to;

namespace solve1 {
	int seq[MAXN];
	
	bool check() {
		Q cur = fr;
		for (int i = 0; i < ops; ++i) {
			if (seq[i] == 1) {
				int x = cur[0], y = cur[1];
				cur.pop_front();
				cur.pop_front();
				cur.push_back(x ^ y);
			} else {
				int l = cur.size();
				int x = cur[l - 1], y = cur[l - 2];
				cur.pop_back();
				cur.pop_back();
				cur.push_front(x ^ y);
			}
		}
		for (int i = 0; i < m; ++i) {
			if (cur[i] != to[i]) return false;
		}
		return true;
	}
	
	bool dfs(int i) {
		if (i == ops) {
			if (check()) return true;
			return false;
		}
		seq[i] = 1;
		if (dfs(i + 1)) return true;
		seq[i] = 2;
		if (dfs(i + 1)) return true;
		return false;
	}
	
	void work() {
		if (dfs(0)) {
			puts("Yes");
			for (int i = 0; i < ops; ++i) {
				putchar('0' + seq[i]);
				putchar(' ');
			}
			putchar('\n');
		} else {
			puts("No");
		}
	}
} // namespace solve1

signed main() {
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);
	
	int C = qread();
	int T = qread();
	while (T--) {
		n = qread();
		m = qread();
		ops = n - m;
		fr.clear();
		to.clear();
		for (int i = 0; i < n; ++i) {
			fr.push_back(qread());
		}
		for (int i = 0; i < m; ++i) {
			to.push_back(qread());
		}
		if (C <= 2) {
			solve1::work();
		} else {
			int sum1, sum2;
			sum1 = sum2 = 0;
			for (int i = 0; i < n; ++i) {
				sum1 ^= fr[i];
			}
			for (int i = 0; i < m; ++i) {
				sum2 ^= to[i];
			}
			if (sum1 != sum2) {
				puts("No");
			} else {
				puts("Yes");
				for (int i = 0; i < ops; ++i) {
					putchar('1');
					putchar(' ');
				}
				putchar('\n');
			}
		}
	}
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}