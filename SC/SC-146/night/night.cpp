#include <iostream>
#include <deque>

using namespace std;

constexpr int N = 255;
int c, T, n, m, a[N], b[N];
bool act[N];

deque <int> dq;

int tmp1, tmp2;
inline bool check () {
	dq.clear();
	for (int i = 1; i <= n; ++ i) dq.push_back(a[i]);
	for (int i = 1; i <= n - m; ++ i) {
		if (act[i]) {
			tmp1 = dq.back(); dq.pop_back();
			tmp2 = dq.back(); dq.pop_back();
			dq.push_front(tmp1 ^ tmp2);
		} else {
			tmp1 = dq.front(); dq.pop_front();
			tmp2 = dq.front(); dq.pop_front();
			dq.push_back(tmp1 ^ tmp2);
		}
	}
	for (int i = 1; i <= m; ++ i) {
		if (b[i] != dq.front()) return false;
		dq.pop_front();
	}
	return true;
}

bool dfs (int x) {
	if (x == n - m + 1) return check();
	act[x] = false;
	if (dfs(x + 1)) return true;
	act[x] = true;
	if (dfs(x + 1)) return true;
	return false;
}

inline void solve () {
	cin >> n >> m;
	for (int i = 1; i <= n; ++ i) cin >> a[i];
	for (int i = 1; i <= m; ++ i) cin >> b[i];
	if (dfs(1)) {
		cout << "Yes\n";
		for (int i = 1; i <= n - m; ++ i) cout << act[i] + 1 << ' ';
		cout << '\n';
	} else {
		cout << "No\n";
	}
}

int main () {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	//freopen("recall.in", "r", stdin);
	//freopen("recall.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> c >> T;
	while (T --) solve();
	return 0;
}