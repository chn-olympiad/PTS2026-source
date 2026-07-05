#include <bits/stdc++.h>
using namespace std;

namespace gxk {
	void main();
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	gxk::main();
	return 0;
}

// ---

#define int long long
namespace gxk {
	const int maxn = 260;
	
	int C, T, n, k, dp[maxn][maxn * maxn][2];
	string s, t, h;
	
	void main() {
		cin >> C >> T;
		while (T--) {
			cin >> n >> k >> s;
			if (n <= 15) {
				for (int i = n; i <= 15; i++) {
					int J = (1 << i);
					for (int j = 0; j < J; j++) {
						t.clear();
						for (int k = 0; k < i; k++) {
							t.push_back('0' + (j >> k & 1));
						}
						for (int r = n - 1; r < i; r++) {
							h.clear();
							for (int l = r - n + 1; l <= r; l++) h.push_back(t[l]);
							if (h == s) goto Ams;
						}
						continue;
						Ams: ;
						int cnt = 0;
						for (int l = 0; l < i; l++) {
							h.clear();
							for (int r = l; r < i; r++) {
								h.push_back(t[r]);
								if (h < s) cnt++;
							}
						}
						if (cnt == k) {
							cout << t << '\n';
							goto con;
						}
					}
				}
				cout << "Impossible\n";
				con: ;
				continue;
			}
		}
		
		return ;
	}
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/
