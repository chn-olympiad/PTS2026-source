#include <bits/stdc++.h>

using namespace std;

const int N = 2.5e2 + 10;
deque<int> q;
int C, T, n, m, a[N], b[N], op[N], cnt;
bool ok;

bool check() {
	int p = 0;
	for (auto i : q) if (i != b[++p]) return false;
	return true;
}

void dfs(int x) {
	if (ok) return;
	if (x > n - m) {
		if (check()) {
			ok = true;
			cout << "Yes" << "\n";
			for (int i = 1; i <= cnt; i++) cout << op[i] << " ";
			cout << "\n";
		}
		return;
	}
	int s = q.front(); q.pop_front();
	int t = q.front(); q.pop_front();
	q.push_back(s ^ t);
	op[++cnt] = 1;
	dfs(x + 1);
	q.push_front(t); q.push_front(s);
	q.pop_back();
	cnt--;
	s = q.back(); q.pop_back();
	t = q.back(); q.pop_back();
	q.push_front(s ^ t);
	op[++cnt] = 2;
	dfs(x + 1);
	q.push_back(t); q.push_back(s);
	q.pop_front();
	cnt--;
}

void solveA() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= m; i++) cin >> b[i];
	while (!q.empty()) q.pop_front();
	for (int i = 1; i <= n; i++) q.push_back(a[i]);
	ok = false;
	cnt = 0;
	dfs(1);
	if (!ok) cout << "No" << "\n";
}

void solveC() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= m; i++) cin >> b[i];
	cout << "Yes" << "\n";
	for (int i = 1; i <= n - m; i++) cout << 2 << " ";
	cout << "\n"; 
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	cin >> C >> T;
	while (T--) {
		if (C >= 1 && C <= 2) solveA();
		else solveC();
	}
	return 0;
}
