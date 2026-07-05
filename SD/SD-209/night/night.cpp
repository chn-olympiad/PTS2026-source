#include <bits/stdc++.h>

using namespace std;

const int N = 1e5 + 10;

int n, m, a[N], b[N], p[N];
bool ok = 0;

void dfs(int t)
{
	if (ok) return;
	if (t > n - m) {
		deque<int> dq;
		for (int i = 1; i <= n; i++) dq.push_back(a[i]);
		for (int i = 1; i <= n - m; i++) {
			int op = p[i];
			if (op == 1) {
                int x = dq.front(); dq.pop_front();
                int y = dq.front(); dq.pop_front();
                dq.push_back(x ^ y);
            } else  {
                int x = dq.back(); dq.pop_back();
                int y = dq.back(); dq.pop_back();
                dq.push_front(x ^ y);
            }
		}
        bool match = true;
        for (int i = 0; i < m; i++) {
            if (dq[i] != b[i + 1]) {
                match = false;
                break;
            }
        }
        if (match) {
        	ok = 1;
        	cout << "Yes\n";
        	for (int i = 1; i <= n - m; i++) cout << p[i] << " ";
        	cout << "\n";
        }
		return;
	}
	p[t] = 1; dfs(t + 1);
	p[t] = 2; dfs(t + 1);
}

void solve()
{
	cin >> n >> m;
	int s1 = 0, s2 = 0;
	for (int i = 1; i <= n; i++) cin >> a[i], s1 ^= a[i];
	for (int i = 1; i <= m; i++) cin >> b[i], s2 ^= b[i];
	if (n - m <= 25) {
		ok = 0;
		dfs(1);
		if (!ok) cout << "No\n";
	} else {
		if (s1 == s2) {
			cout << "Yes\n";
			for (int i = 0; i < n - m; i++) cout << "1 ";
			cout << "\n";
		} else cout << "No\n";
	}
}

int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin.tie(0)->ios::sync_with_stdio(false);
	int c, _; cin >> c >> _;
	while (_--) solve(); 
	return 0;
}

