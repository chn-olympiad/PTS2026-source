#include <bits/stdc++.h>
using namespace std;
struct IO {
	IO() {
		freopen("night.in", "r", stdin);
		freopen("night.out", "w", stdout);
	}
	~IO() {
		fclose(stdin);
		fclose(stdout);
	}
};
IO io;
int Tid, T;
const int N = 260;
int n, m;
int a[N], b[N];
namespace BF1 {
	int tmp[20];
	int Work(int n, int op) {
		if (op == 0) {
			int x = tmp[1] ^ tmp[2];
			for (int i = 3; i <= n; i++) tmp[i - 2] = tmp[i];
			n--;
			tmp[n] = x;
			return n;
		}
		int x = tmp[n] ^ tmp[n - 1];
		for (int i = n - 1; i >= 2; i--) tmp[i] = tmp[i - 1];
		tmp[1] = x;
		return n - 1;
	}
	bool Check() {
		for (int i = 1; i <= m; i++) if (b[i] != tmp[i]) return 0;
		return 1;
	}
	void Main() {
		for (int i = 0; i < 1 << (n - m); i++) {
			memcpy(tmp, a, sizeof (tmp));
			int len = n;
			for (int j = 0; j < n - m; j++) len = Work(len, i >> j & 1);
			// if (i == 1) {
			// 	for (int i = 1; i <= len; i++) cerr << tmp[i] << " \n"[i == len];
			// 	exit(0);
			// }
			if (Check()) {
				puts("Yes");
				if (n - m == 0) {
					puts("");
				}
				else {
					for (int j = 0; j < n - m; j++) printf("%d%c", (i >> j & 1) + 1, " \n"[j == n - m - 1]);
				}
				return;
			}
		}
		puts("No");
	}
}
namespace BF2 {
	void Main() {
		int xo = 0;
		for (int i = 1; i <= n; i++) xo ^= a[i];
		if (xo != b[1]) return puts("No"), void();
		else {
			puts("Yes");
			if (n == m) {
				puts("");
			}
			else {
				for (int i = 0; i < n - m; i++) printf("2%c", " \n"[i == n - m - 1]);
			}
			return;
		}
	}
}
void Solve() {
	scanf("%d%d", &n, &m);
	for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
	for (int i = 1; i <= m; i++) scanf("%d", &b[i]);
	if (m == 1) return BF2::Main();
	if (n <= 16) return BF1::Main();
}
int main() {
	scanf("%d%d", &Tid, &T);
	while (T--) Solve();
	return 0;
}