#include<bits/stdc++.h>
using namespace std;
#define N 20
int c, t, n, k, a[N], m, b[N];
string aa;
bool flag = 0;
void dfs(int x) {
	if (flag) return;
//	cout << x << " ";
	if (x > m) {
		string s = "";
		bool ff = 0;
		for (int i = 1; i <= m - n + 1; i++) {
			bool tmp = 1;
			for (int j = i; j <= i + n - 1; j++)
				if (b[j] != a[j - i + 1]) {
//					cout << b[j] << " " << a[j - i + 1] <<"\n";
					tmp = 0;
					break;
				}
			ff |= tmp;
		}
		if (ff == 0) return;
		int cnt = 0;
		for (int i = 1; i <= m; i++) {
			s = "";
			for (int j = i; j <= m; j++) {
				s += (char)(b[j] + '0');
				if (s < aa) cnt++;
			}
		}
		if (cnt == k) {
			flag = 1;
			for (int i = 1; i <= m; i++) cout << b[i];
			cout << "\n";
		}
		return;
	}
	b[x] = 0;
	dfs(x + 1);
	b[x] = 1;
	dfs(x + 1);
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	while (t--) {
		cin >> n >> k;
		flag = 0;
		cin >> aa;
		for (int i = 1; i <= n; i++) {
			a[i] = aa[i - 1] - '0';
		}
		for (m = n; m <= 15; m++) {
//			cout << m << " ";
			dfs(1);
			if (flag) break;
		}
		if (!flag) cout << "Impossible\n";
	}
	return 0;
}