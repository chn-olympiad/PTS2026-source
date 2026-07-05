#include <bits/stdc++.h>

#define rep(i, s, e) for(int i = s; i <= (e); ++i)
#define _rep(i, s, e) for(int i = s; i >= (e); --i)
#define fep(i, s, e) for(int i = s; i < (e); ++i)
#define _fep(i, s, e) for(int i = s; i > (e); --i)

// #define int long long
#define pii pair<int, int>

using namespace std;

constexpr int inf = numeric_limits<int>::max() >> 1;
constexpr int ninf = numeric_limits<int>::min() >> 1;
constexpr int mod = 998244353;
constexpr double eps = 1e-9;

int n, m, a[255], b[255];

namespace A {
	int op[255], cur[755], l, r;
	bool flag, tag;
	void dfs(int x) {
		if(x > n - m) {
			tag = 1;
			rep(i, 1, m) {
				if(cur[l - 1 + i] != b[i]) {
					tag = 0;
					break;
				}
			}
			if(tag) {
				puts("Yes");
				rep(i, 1, n - m) {
					if(i > 1) putchar(' ');
					putchar('0' ^ op[i]);
				}
				putchar('\n');
				flag = 1;
			}
			return;
		}
		int a, b;
		//
		op[x] = 1;
		a = cur[l++];
		b = cur[l++];
		cur[++r] = a ^ b;
		dfs(x + 1);
		if(flag) return;
		--r;
		cur[--l] = b;
		cur[--l] = a;
		//
		op[x] = 2;
		a = cur[r--];
		b = cur[r--];
		cur[--l] = a ^ b;
		dfs(x + 1);
		if(flag) return;
		++l;
		cur[++r] = b;
		cur[++r] = a;
		return;
	}
	void solve() {
		l = n + 1, r = 2 * n;
		rep(i, 1, n) {
			cur[n + i] = a[i];
		}
		flag = 0;
		dfs(1);
		if(not flag) {
			puts("No");
			return;
		}
		return;
	}
}

namespace B {
	int sum;
	void solve() {
		sum = 0;
		rep(i, 1, n) {
			sum ^= a[i];
		}
		if(sum == b[1]) {
			puts("Yes");
			rep(i, 1, n - m) {
				if(i > 1) putchar(' ');
				putchar('1');
			}
			putchar('\n');
		} else puts("No");
		return;
	}
}

namespace C {
	void solve() {
		A::solve();
		return;
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c, T; cin >> c >> T;
	while(T--) {
		cin >> n >> m;
		rep(i, 1, n) {
			cin >> a[i];
		}
		rep(i, 1, m) {
			cin >> b[i];
		}
		if(c <= 2) A::solve();
		else if(c <= 3) B::solve();
		else C::solve();
	}
	return 0;
}

/*
log
12:45 开题
12:50 拿 12 分跑路吧，还要在 linux 上测
12:53 B 写完了
12:07 终于写完 A 了，上 linux
*/