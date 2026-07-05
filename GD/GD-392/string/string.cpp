#include <bits/stdc++.h>
using namespace std;
const int N = 205;
int id;
void work() {
	int n, k;
	string s;
	cin >> n >> k >> s;
	int c = 0;
	for (int i = 0; i < n; i++)
		for (int j = 1; j <= n - i; j++)
			if (s.substr(i, j) < s) ++c;
	if (c > k) {
		puts("Impossible");
		return;
	}
	if (id <= 3) {
		for (int i = n; i <= 15; i++)
			for (int j = 0; j < 1 << i; j++) {
				string T = "";
				for (int l = 0; l < i; l++)
					T += '0' + ((j >> l) & 1);
				bool f = 0;
				for (int l = 0; l <= i - n; l++)
					if (T.substr(l, n) == s) {f = 1; break;}
				if (f) {
					int cnt = 0;
					for (int l = 0; l < i; l++)
						for (int p = 1; p <= i - l; p++)
							if (T.substr(l, p) < s) ++cnt;
					if (cnt == k) {cout << T; puts(""); return;}
				}
			}
		puts("Impossible");
		return;
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int _;
	scanf("%d%d", &id, &_);
	while (_--) work();
	return 0;
}
