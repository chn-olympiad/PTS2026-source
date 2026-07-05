/*
	author: WilliamFranklin
	AFOed on 2026/3/8
*/
#include <bits/stdc++.h>
using namespace std;
#define x first
#define y second
#define mp(Tx, Ty) make_pair(Tx, Ty)
#define For(Ti, Ta, Tb) for(auto Ti = (Ta); Ti <= (Tb); Ti++)
#define Dec(Ti, Ta, Tb) for(auto Ti = (Ta); Ti >= (Tb); Ti--)
#define debug(...) fprintf(stderr, __VA_ARGS__)
#define range(Tx) begin(Tx),end(Tx)
const int N = 55, M = 2005;
int n, k;
char s[N];
namespace Sub1 {
	string ans = "                    ";
	int get(string t, int len) {
		int cnt = 0;
		bool hv = 0;
		For(i, 0, len - 1) {
			bool f = 0, g = 1;
			For(j, i, len - 1) {
				int l = j - i + 1;
				if (l <= n && g && t[j] < s[l]) f = 1;
				if (l <= n && t[j] != s[l]) g = 0;
				if (f || l < n && g) cnt++;
				if (l == n && g) hv = 1; 
			}
		}
		return cnt * hv;
	}
	void dfs(int x, string now) {
		if (x >= ans.size()) return; 
		if (x) {
			if (get(now, x) == k) {
				ans = now;
				return ;
			}
		}
		if (x == 15) return;
		string A = now + '0';
		dfs(x + 1, A);
		string B = now + '1';
		dfs(x + 1, B);
	}
	void work() {
		ans = "                    ";
		dfs(0, "");
		if (ans[0] != ' ') cout << ans << '\n';
		else cout << "Impossible\n";
	}
}
namespace Sub2 {
	int f[M], pre[M];
	int calc(int x) {
		if (x < n) return x * (x + 1) / 2;
		return (n - 1) * (x + x - n + 2) / 2; 
	}
	void work() {
		memset(f, 0x3f, sizeof(f));
		For(j, n, k) if (calc(j) <= k) f[calc(j)] = j, pre[calc(j)] = j;
		For(i, 0, k) {
			if (f[i] == 0x3f3f3f3f) continue;
			For(j, 1, k) {
				if (calc(j) + i > k) break;
				int x = calc(j) + i;
				if (f[x] > f[i] + 1 + j) {
					pre[x] = j;
					f[x] = f[i] + 1 + j;
				}
			}
		}
		if (f[k] == 0x3f3f3f3f) cout << "Impossible\n";
		else {
			string s = "";
			int S = k;
			while (S) {
				int p = pre[S];
				For(i, 1, p) s += '0';
				if (S - calc(p)) s += '1';
				S -= calc(p);
			}
			cout << s << '\n';
		}
	}
}
int main() {
	assert(freopen("string.in", "r", stdin));
	assert(freopen("string.out", "w", stdout));
	cin.tie(nullptr)->sync_with_stdio(false);
	int c, T;
	cin >> c >> T;
	while (T--) {
		cin >> n >> k >> s + 1;
		if (c <= 3) Sub1::work();
		else if (c <= 6) Sub2::work();
		else cout << "Impossible\n";
	}
	return 0;
}
/*
4 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000

*/
