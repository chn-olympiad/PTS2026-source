#include <bits/stdc++.h>

using namespace std;
bool cmp(int A, int n, int B, int m) {
	if (n == m) return A < B;
	else if (n < m) return (A << (m - n)) <= B;
	return A < (B << (n - m));
}
int check(int S, int m, int s, int n) {
	const int mk = (1 << n) - 1;
	bool f = true;
	for (int i = 0; i <= m - n; i++) {
		if (((S >> i) & mk) == s) {
			f = false;
			break;
		}
	}
	if (f) return -1;
	int sum = 0;
	for (int i = 0; i < m; i++) {
		for (int j = i; j < m; j++) {
			sum += cmp((S >> i) & ((1 << (j - i + 1)) - 1), j - i + 1, s, n); 
		}
	}
	return sum;
}

void solve1() {
	int n, k, t = 0;
	string s;
	cin >> n >> k >> s;
	if (k < n - 1) {
		cout << "Impossible\n";
		return;
	}
	for (int i = 0; i < n; i++) {
		t <<= 1;
		t |= (s[i] ^ 0x30); 
	}
	for (int i = n; i <= 15; i++) {
		for (int S = 0; S < (1 << i); S++) {
			if (check(S, i, t, n) == k) {
				for (int j = i - 1; ~j; j--) cout << ((S >> j) & 1);
				cout << '\n';
				return;
			}
		}
	}
	cout << "Impossible\n";
}
int calc(int n, int top) {
	int res = 0;
	while (n) {
		int ct = 1;
		for (int i = 2; i < top; i++) {
			if (i * (i + 1) / 2 <= n) ct = i;
			else break;
		}
		res += ct + 1;
		n -= ct * (ct + 1) / 2;
	}
	return res;
}
void solve2() {
	int n, k;
	string s;
	cin >> n >> k >> s;
	const int cnt = n * (n + 1) / 2 - 1;
	if (k < cnt) {
		cout << "Impossible\n";
		return;
	}
	cout << s;
	k -= cnt;
	int mn = 0x3f3f3f3f, ans = 0;
	for (int i = 0; i * (n - 1) <= k; i++) {
		int c = i + calc(k - i * (n - 1), n);
		if (c <= mn) {
			mn = c;
			ans = i;
		}
	}
	while (ans--) {
		cout << '0';
		k -= n - 1; 
	}
	while (k) {
		cout << '1';
		int ct = 1;
		for (int i = 2; i < n; i++) {
			if (i * (i + 1) / 2 <= k) ct = i;
			else break;
		}
		k -= ct * (ct + 1) / 2;
		while (ct--) cout << '0';
	}
	cout << '\n';
}

void solve3() {
	int n, k;
	string s;
	cin >> n >> k >> s;
	int cnt = n * (n + 1) / 2 - 1;
	if (k < cnt) {
		cout << "Impossible\n";
		return;
	}
	for (int len = n;; len++) {
		int l = len * (len + 1) / 2 - 1 - len;
		int r = len * (len + 1) / 2 - 1;
		if (l <= k && k <= r) {
			int bk = r - k;
			int fr = len - n - bk;
			while (fr--) cout << '0';
			cout << s;
			while (bk--) cout << '0';
			cout << '\n';
			return;
		}
	}
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false), cin.tie(nullptr);
	int c, t;
	cin >> c >> t;
	if (c <= 3) {
		while (t--) solve1();
	} else if (c <= 6) {
		while (t--) solve2();
	} else if (c <= 9) {
		while (t--) solve3();
	} else {
		while (t--) solve1();
	}
	return 0;
}
