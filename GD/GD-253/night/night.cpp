#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
#include <queue>
#define mems(x, v) memset((x), (v), sizeof (x))
#define mcpy(x, y) memcpy((x), (y), sizeof (x))
using namespace std;
typedef pair <int, int> pii;
typedef long long ll;
typedef unsigned long long ull;
typedef long double wisdom;

const int N = 255;
int id, a[N], b[N];
void solve() {
	int n, m, X = 0, Y = 0; scanf("%d%d", &n, &m);
	for (int i = 1; i <= n; i++) scanf("%d", &a[i]), X ^= a[i];
	for (int i = 1; i <= m; i++) scanf("%d", &b[i]), Y ^= b[i];
	if (X != Y) {puts("No"); return;}
	if (id == 1 || id == 2) {
		deque <int> dq;
		for (int S = 0; S < (1 << (n - m)); S++) {
			for (int i = 1; i <= n; i++) dq.push_back(a[i]);
			for (int i = 0; i < n - m; i++) {
				if (S >> i & 1) {
					int x = dq.front(); dq.pop_front();
					int y = dq.front(); dq.pop_front();
					dq.push_back(x ^ y);
				} else {
					int x = dq.back(); dq.pop_back();
					int y = dq.back(); dq.pop_back();
					dq.push_front(x ^ y);
				}
			}
			vector <int> Ve; while (!dq.empty()) Ve.push_back(dq.front()), dq.pop_front();
			bool FL = true; for (int i = 1; i <= m; i++) if (Ve[i - 1] != b[i]) {FL = false; break;}
			if (FL) {
				puts("Yes"); for (int i = 0; i < n - m; i++) printf("%d ", (S >> i & 1) ? 1 : 2); puts("");
				return;
			}
		}
		puts("No");
		return;
	}
	if (id == 3) {
		puts("Yes"); for (int i = 1; i < n; i++) printf("1 "); puts("");
		return;
	}
	if (id == 5 || id == 6) {
		for (int l = 1; l <= n; l++) for (int r = l; r <= n; r++) if (r - l + 1 != n) {
			int lab = -1, val = 0;
			if ((r - l + 1) % 3 == 1) {
				if (l % 3 == 1) lab = 2; else if (l % 3 == 0) lab = 1;
			} else if ((r - l + 1) % 3 == 2) {
				if (l % 3 == 1) lab = 2; else if (l % 3 == 2) lab = 1;
			}
			for (int i = l; i <= r; i++) val ^= a[i];
			if ((lab == 1 && b[1] == val) || (lab == 2 && b[2] == val)) {
				puts("Yes"); for (int i = 1; i <= n - m; i++) printf("1 "); puts("");
				return;
			}
		}
		puts("No");
		return;
	}
	puts("Yes"); for (int i = 1; i <= n - m; i++) printf("1 "); puts("");
}
int main() {
	freopen("night.in", "r", stdin); freopen("night.out", "w", stdout);
	int T; scanf("%d%d", &id, &T); while (T--) solve();
	return 0;
}
