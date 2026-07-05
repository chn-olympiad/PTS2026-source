/*
 
 */

#include <bits/stdc++.h>
typedef long long ll;
const int INF = 0x3f3f3f3f, _INF = 0xc0c0c0c0;
const ll LLINF = 0x3f3f3f3f3f3f3f3f, _LLINF = 0xc0c0c0c0c0c0c0c0;

const int N = 255;
int c, t, n, a[N], b[N], m;
std::vector<int> ans;
int q[3 * N], front = 0, back = -1;
bool ok = false;

void dfs(int cnt) {
	if (ok) return;
	
	if (cnt >= n - m) {
		for (int i = front; i <= back; i++) {
			if (q[i] != b[i - front + 1]) return;
		}
		ok = true;
		std::cout << "Yes\n";
		for (auto const &i : ans) std::cout << i << ' ';
		std::cout << '\n';
		return;
	}
	
	int x = q[front], y = q[front + 1];
	front += 2;
	q[++back] = x ^ y;
	ans.push_back(1);
	dfs(cnt + 1);
	ans.pop_back();
	back--;
	q[--front] = y; q[--front] = x;
	
	x = q[back], y = q[back - 1];
	back -= 2;
	q[--front] = x ^ y;
	ans.push_back(2);
	dfs(cnt + 1);
	ans.pop_back();
	front++;
	q[++back] = y; a[++back] = x;
}

void solve() {
	std::cin >> n >> m;
	for (int i = 1; i <= n; i++) std::cin >> q[i + n];
	front = n + 1; back = 2 * n;
	for (int j = 1; j <= m; j++) std::cin >> b[j];
	ok = false;
	dfs(0);
	if (!ok) std::cout << "No\n";
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	std::ios::sync_with_stdio(false); std::cin.tie(0);
	std::cin >> c >> t;
	while (t--) solve();
	return 0;
}

/*
 * Today is bad and I'm bad. 46 pts isn't enough to do anything.
 * */
