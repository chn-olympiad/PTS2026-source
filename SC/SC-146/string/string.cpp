#include <iostream>

using namespace std;

constexpr int N = 255;
int c, T, n, k;
bool g[N];
int len;
bool mad[N];

inline bool lessthan (int l, int r) {
	int pos1 = 1, pos2 = l;
	while (pos2 <= r) {
		if (g[pos1] != mad[pos2]) return mad[pos2] < g[pos1];
		pos1 ++, pos2 ++;
	}
	return n > (r - l + 1);
}
inline bool thesame (int l, int r) {
	if ((r - l + 1) != n) return false;
	for (int i = 1; i <= n; ++ i) {
		if (g[i] != mad[l - 1 + i]) return false;
	}
	return true;
}
inline bool check () {
	int cnt = 0;
	bool F = false;
	for (int l = 1; l <= len; ++ l) {
		for (int r = l; r <= len; ++ r) {
			cnt += lessthan(l, r);
			if (thesame(l, r)) F = true;
		}
	}
	return (cnt == k) and F;
}

bool dfs (int x) {
	if (x == len + 1) return check();
	mad[x] = 0;
	if (dfs(x + 1)) return true;
	mad[x] = 1;
	if (dfs(x + 1)) return true;
	return false;
}

inline void solveA () {
	for (len = n; len <= 15; ++ len) {
		if (dfs(1)) {
			for (int i = 1; i <= len; ++ i) cout << mad[i];cout << '\n';
			return;
		}
	}
	cout << "Impossible\n";
}
//inline void solveB () {
//	
//}

inline void solve () {
	cin >> n >> k;
	char inp;
	for (int i = 1; i <= n; ++ i) {
		cin >> inp;
		g[i] = (inp == '1');
	}
	if (c >= 1 and c <= 3) solveA();
//	if (c >= 4 and c <= 6) solveB();
//	if (c >= 7 and c <= 9) solveC();
//	if (c >= 10 and c <= 12) solveD();
}

int main () {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	//freopen("recall.in", "r", stdin);
	//freopen("recall.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> T;
	while (T --) solve();
	return 0;
}