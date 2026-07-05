#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <cctype>
#include <cmath>
#include <algorithm>
#include <vector>
#include <queue>
#include <set>
#include <map>

/*
Industry,
What a perfect word for a person barely holding onto his dear life.
Industry by which I was named,
Seems so distant when you think.
The Industry O so kind in form,
Shall reveal us the truth of it all:
It is the one who cares less, cares more.

Etiam magno labore facamus, nihil vita nobis dedit, sine vita ipsa.
*/

#define FILENAME "industry"

int qread() {
	int val = 0; char c;
	while (isspace(c = getchar()));
	do val = (val << 1) + (val << 3) + (c - '0'); while (isdigit(c = getchar()));
	return val;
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
	while (n--) putchar(qbuf[n]);
	return;
}
inline char checkchar(char const c) {
	return isspace(c) || c == EOF;
}
int readstr(char *s) {
	int n = 0; char c;
	while (isspace(c = getchar()));
	do s[n++] = c; while (!checkchar(c = getchar()));
	return n;
}

#define MAXN (1000+4)
#define MAXM (MAXN << 1)

int C, n, m;
int head[MAXN];
int next[MAXM], point[MAXM];
int ecount;

void add_sin(int u, int v) {
	next[ecount] = head[u];
	head[u] = ecount;
	point[ecount] = v;
	++ecount;
}
void add_dbl(int u, int v) {
	add_sin(u, v);
	add_sin(v, u);
}

void clear();

int s, t, ox, oy, r;

struct Prod {
	std::vector<Prod> v;
	bool operator<(Prod const &rhs) {
		int len = std::min(v.size(), rhs.v.size());
		for (int i = 0; i < len; ++i) {
			if (v[i] < rhs.v[i]) return true;
			else if (!(v[i] == rhs.v[i])) return false;
		}
		return v.size() < rhs.v.size();
	}
	bool operator==(Prod const &rhs) {
		if (v.size() != rhs.v.size()) return false;
		for (int i = 0; i < v.size(); ++i) {
			if (!(v[i] == rhs.v[i])) return false;
		}
		return true;
	}
	void show() {
		putchar('{');
		for (int i = 0; i < v.size(); ++i) {
			if (i) putchar(',');
			v[i].show();
		}
		putchar('}');
	}
};

Prod prod[MAXN];
int sort[MAXN];

void dfs2(int u, int p, int base) {
	prod[base].v.push_back(prod[u]);
	for (int e = head[u]; e; e = next[e]) {
		int v = point[e];
		if (v == p) continue;
		dfs2(v, u, base);
	}
}

void dfs(int u, int p) {
//	printf("dfs %d\n", u);
	prod[u].v.clear();
	for (int e = head[u]; e; e = next[e]) {
		int v = point[e];
		if (v == p) continue;
		dfs(v, u);
		dfs2(v, u, u);
	}
	std::sort(prod[u].v.begin(), prod[u].v.end());
}

int target;
bool compare(int x, int y) {
	if (prod[x] == prod[y]) {
		if (y == target) return true;
		return false;
	}
	bool b =  prod[x] < prod[y];
//	prod[x].show();
//	printf(" < ");
//	prod[y].show();
//	printf("?   %d\n", (int) b);
	return b;
}

int f(int x, int y) {
	dfs(x, 0);
	target = y;
	std::sort(sort + 1, sort + n + 1, compare);
//	printf("SORTED:\n");
//	for (int i = 1; i <= n; ++i) {
//		printf("%d = ", sort[i]);
//		prod[sort[i]].show();
//		putchar('\n');
//	}
	for (int i = 1; i <= n; ++i) {
		if (sort[i] == y) return n - i + 1;
	}
	return -1;
}

signed main() {
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);

	clear();
	
	C = qread();
	n = qread();
	for (int i = 1; i < n; ++i) {
		add_dbl(qread(), qread());
	}
	for (int i = 1; i <= n; ++i) {
		sort[i] = i;
	}
	m = qread();
	for (int Q = 0; Q < m; ++Q) {
		s = qread();
		t = qread();
		ox = qread();
		oy = qread();
		r = qread();
		int ans = f(s, t);
//		printf("ans = %d\n", ans);
		if (ans == r) {
			puts("1");
		} else {
			puts("0");
		}
	}
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}

void clear() {
	memset(head, 0, sizeof head);
	ecount = 2;
}

/*
1
5
1 2
1 3
1 4
1 5
999
*/