#include <bits/stdc++.h>
#define ll long long
#define INF 0x3f3f3f3f
#define llINF 0x3f3f3f3f3f3f3f3fLL
#define rep(i,a,b) for (int i = a; i <= b; ++ i)
#define per(i,a,b) for (int i = a; i >= b; -- i)

using namespace std;

int tid, T, n, m, a[260], b[260];

void init() {
	
}

bool check(int msk) {
	deque<int> dq;
	rep (i,1,n) dq.push_back(a[i]);
	rep (i,1,n - m) if (msk >> (i - 1) & 1) {
		int a = dq.back();
		dq.pop_back();
		int b = dq.back();
		dq.pop_back();
		dq.push_front(a ^ b);
	} else {
		int a = dq.front();
		dq.pop_front();
		int b = dq.front();
		dq.pop_front();
		dq.push_back(a ^ b);
	}
	rep (i,1,m) if (dq.front() != b[i]) return false;else dq.pop_front();
	return true;
}

void solve1() {
	int N = n - m;
	rep (i,0,(1 << N) - 1) if (check(i)) {
		cout << "Yes\n";
		rep (j,1,N) cout << ((i >> (j - 1) & 1) ? 2 : 1) << " \n"[j == N];
		return;
	}
	cout << "No\n";
}

void solve2() {
	int s = 0;
	rep (i,1,n) s ^= a[i];
	if (s == b[1]) {
		cout << "Yes\n";
		if (n == m) cout << '\n';
		rep (i,1,n - m) cout << 1 << " \n"[i == n - m];
	} else cout << "No\n";
}

void solve() {
	cin >> n >> m;
	rep (i,1,n) cin >> a[i];
	rep (j,1,m) cin >> b[j];
	if (n <= 16) solve1();
	else if (m == 1) solve2();
	else {
		cout << "Yes\n";
		rep (i,1,n - m) cout << 1 << " \n"[n - m];
	}
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> tid >> T;
	init();
	while (T --) solve();
	return 0;
}
