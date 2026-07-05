#include <bits/stdc++.h>
#define ll long long
#define INF 0x3f3f3f3f
#define llINF 0x3f3f3f3f3f3f3f3fLL
#define rep(i,a,b) for (int i = a; i <= b; ++ i)
#define per(i,a,b) for (int i = a; i >= b; -- i)

using namespace std;

int tid, T, n, k, a[210];

void init() {
	
}

bool check(int L, int msk) {
	bool flag = true;
	rep (i,1,L - n + 1) {
		bool galf = true;
		rep (j,i,i + n - 1) if (a[j - i + 1] != (msk >> (j - 1) & 1)) {
			galf = false;
			break;
		}
		if (galf) {
			flag = false;
			break;
		}
	}
	if (flag) return false;
	int cnt = 0;
	rep (i,1,L) rep (j,i,L) {
		int flag = 0;
		rep (k,i,j) if (a[k - i + 1] > (msk >> (k - 1) & 1)) {
			flag = 1;
			break;
		} else if (a[k - i + 1] < (msk >> (k - 1) & 1)) {
			flag = -1;
			break;
		}
		if (flag == 0) flag = n <= j - i + 1 ? -1 : 1;
		cnt += max(flag, 0);
	}
	if (cnt == k) return true;
	return false;
}

void print(int L, int msk) {
	rep (i,1,L) cout << (msk >> (i - 1) & 1);
	cout << '\n';
}

void solve1() {
	rep (i,n,15) rep (j,0,(1 << i) - 1) if (check(i, j)) return void(print(i, j));
	cout << "Impossible\n";
}

void solve2() {
	int lst = n + 1, lef = k - n * (n + 1) / 2 + 1;
	if (lef == 0) {
		rep (i,1,n) cout << a[i];
		cout << '\n';
		return;
	}
	if (lef < 0) {
		cout << "Impossible\n";
		return;
	}
	deque<int> dq;
	rep (i,1,n) dq.push_back(a[i]);
	while (lef != 0) {
		int temp = min(n - 1, lst);
		if (temp <= lef) lef -= temp, dq.push_front(0), ++ lst;
		else lst = 1, dq.push_front(1);
	}
	while (!dq.empty()) (cout << dq.front()), dq.pop_front();
	cout << '\n';
}

void solve() {
	cin >> n >> k;
	rep (i,1,n) {
		char c;
		cin >> c;
		a[i] = c == '1';
	}
	if (tid <= 3) solve1();
	else if (tid <= 6) solve2();
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> tid >> T;
	init();
	while (T --) solve();
	return 0;
}
