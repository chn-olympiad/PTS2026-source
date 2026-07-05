#include <bits/stdc++.h>
using namespace std;

#define ull unsigned long long
#define set tes
// 5D dp (although 1 is 0/1)

char s[55], ans[3005];
int bd[55], bdlen[55], to[55][2];

// f[i][sum][yes][bd(start)][0/1(n hit)]

struct node {
	int s, y, bd, hit, lst;
	node(int _s = 0, int _y = 0, int _bd = 0, int _hit = 0, int _lst = 0) {
		s = _s, y = _y, bd = _bd, hit = _hit, lst = _lst;
	}
};

bool operator <(node a, node b) {
	#define mp make_pair
	return (mp(a.s, mp(a.y, mp(a.bd, mp(a.hit, a.lst)))))
		 < (mp(b.s, mp(b.y, mp(b.bd, mp(b.hit, b.lst)))));
	#undef mp
}

map<node, node> f[3005];

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int C, t;
	scanf("%d %d", &C, &t);
	while (t--) {
		int n, m;
		scanf("%d %d", &n, &m);
		scanf("%s", s + 1);
		if (n == 1 && s[1] == '0') {
			puts("Impossible");
			continue;
		}
		bd[1] = 0;
		bdlen[1] = 1;
		for (int i = 2; i <= n; i++) {
			bd[i] = bd[i - 1];
			while (bd[i] && s[i] != s[bd[i] + 1]) {
				bd[i] = bd[bd[i]];
			}
			if (s[i] == s[bd[i] + 1]) {
				bd[i]++;
			}
			bdlen[i] = bdlen[bd[i]] + 1;
		}
		for (int i = 0; i <= n; i++) {
			int x;
			x = i;
			while (x && s[x + 1] != '0') {
				x = bd[x];
			}
			if (s[x + 1] == '0') {
				x++;
			}
			to[i][0] = x;
			x = i;
			while (x && s[x + 1] != '1') {
				x = bd[x];
			}
			if (s[x + 1] == '1') {
				x++;
			}
			to[i][1] = x;
		}
		int lim = m / max(n - 1, 1) + n + 1;
		f[0].clear();
		f[0][node(0, 0, 0, 0)] = node(0, 0, 0, 0, -1);
		int I = -1;
		node lst;
		for (int i = 0; i <= lim; i++) {
			f[i + 1].clear();
			for (pair<node, node> x : f[i]) {
				int sum = x.first.s, y = x.first.y, bd = x.first.bd, hit = x.first.hit;
				// cerr << i << " " << sum << " " << y << " " << bd << " " << hit << " " << x.second.lst << endl;
				if (sum == m && hit) {
					I = i;
					lst = x.first;
					break;
				}
				// +0
				// f[i+1][s+y+x_len-(x==s.size())][y + bd_len - (x_len - (s[1]==s[x]))][x]
				int x0 = to[bd][0];
				// cerr << x0 << " ";
				x.first.lst = 0;
				f[i + 1][node(sum + y + bdlen[x0] - (x0 == n) + 1, y + bdlen[bd] - bdlen[x0] + 1, x0, hit || (x0 == n))] = x.first;
				// +1
				// f[i+1][s+y+x_len-(x==s.size())][y][x]
				int x1 = to[bd][1];
				// cerr << x1 << " ";
				x.first.lst = 1;
				f[i + 1][node(sum + y + bdlen[x0] - (x0 == n) + (s[1] == '1'), y, x1, hit || (x1 == n))] = x.first;
			}
			if (I != -1) {
				break;
			}
		}
		if (I == -1) {
			puts("Impossible");
		} else {
			int m = 0;
			while (I) {
				ans[++m] = '0' + f[I][lst].lst;
				lst = f[I][lst];
				lst.lst = 0;
				I--;
			}
			reverse(ans + 1, ans + 1 + m);
			ans[m + 1] = '\0';
			printf("%s\n", ans + 1);
		}
	}
}