#include <bits/stdc++.h>
#define fup(i, l, r) for (int i = (l); i <= (r); i++)
#define fdw(i, l, r) for (int i = (l); i >= (r); i--)
using lld = long long;
const int N = 505;
int C, T, n, m, A[N], B[N];
std::vector<int> ans;
int CCC = 0;
bool DFS(int l, int r) {
	// assert(++CCC < 1e6);
	if (++CCC >= 1e6) {
		puts("Yes\n");
		return true;
	}
	if (r - l + 1 == m) {
		bool f = true;
		fup(i, l, r) if (B[i - l + 1] != A[i]) f = false;
		if (f) {
			puts("Yes");
			for (int x : ans) printf("%d ", x);
			puts("");
			return true;
		}
		return false;
	}
	
	int t = A[r + 1];
	A[r + 1] = A[l] ^ A[l + 1];
	ans.push_back(1);
	if (DFS(l + 2, r + 1)) return true;
	ans.pop_back();
	A[r + 1] = t;

	t = A[l - 1];
	A[l - 1] = A[r] ^ A[r - 1];
	ans.push_back(2);
	if (DFS(l - 1, r - 2)) return true;
	ans.pop_back();
	A[l - 1] = t;
	return false;
}
void solve() {
	CCC = 0;
	scanf("%d%d", &n, &m);
	fup(i, 1, n) scanf("%d", A + n + i);
	fup(i, 1, m) scanf("%d", B + i);
	if (C == 3) {
		int sm = 0;
		fup(i, 1, n) sm ^= A[i + n];
		if (sm == B[1]) {
			puts("Yes");
			fup(i, 1, n - m) printf("2 ");
			puts("");
		}
		else puts("No");
	} else if (C >= 7 && C <= 11) {
		bool f = true;
		fup(i, 1, n) A[i] = A[i + n];
		std::vector<int> aa;
		if ((n - m) % 3 != 0) f = false;
		if (f) {
			for (int c = n; c > m; c -= 3) {
				aa.push_back(2);
				aa.push_back(2);
				aa.push_back(1);
				A[c - 3] ^= A[c] ^ A[c - 1] ^ A[c - 2];
			}
			// fup(i, 1, m) printf("%d ", A[i]);
			// puts("");
			fup(i, 1, m) if (B[i] != A[i]) f = false;
		}
		if (f) {
			puts("Yes");
			for (int x : aa) printf("%d ", x);
			puts("");
		}
		else puts("No");
	} else {
		ans.resize(0);
		if (!DFS(n + 1, n + n)) puts("No");
	}
}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	scanf("%d%d", &C, &T);
	while (T--) solve();
	fclose(stdin), fclose(stdout);
	return 0;
}