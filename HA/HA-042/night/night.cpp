#include <bits/stdc++.h>

using namespace std;

template<typename T>
void read(T& x) {
	x = 0;
	bool f = false;
	char ch = getchar();
	while (!isdigit(ch)) {
		if (ch == '-') f = true;
		ch = getchar();
	}
	while (isdigit(ch)) {
		x = (x << 3) + (x << 1) + (ch ^ 0x30);
		ch = getchar();
	}
	if (f) x = -x;
} 
template<typename T>
void print(const T& x) {
	if (x > 9) print(x / 10);
	putchar((x % 10) ^ 0x30);
}
template<typename T>
void println(T x) {
	if (x < 0) {
		putchar('-');
		x = -x;
	}
	print(x); putchar('\n');
}
template<typename T>
void printcs(T x) {
	if (x < 0) {
		putchar('-');
		x = -x;
	}
	print(x); putchar(' ');
}
void solve() {
	int n, m;
	read(n), read(m);
	vector<int> a(n), b(m);
	int s1 = 0, s2 = 0;
	for (int& i : a) read(i), s1 ^= i; 
	for (int& i : b) read(i), s2 ^= i;
	if (s1 != s2) {
		putchar('N');
		putchar('o');
		putchar('\n');
		return;
	}
	if (m == 1) {
		putchar('Y');
		putchar('e');
		putchar('s');
		putchar('\n');
		n--;
		while (n--) printcs(1);
		putchar('\n');
		return;
	}
	const int d = n - m;
	auto check = [&](int op) {
		deque<int> q;
		for (const auto& i : a) q.push_back(i);
		for (int i = 0; i < d; i++) {
			if ((op >> i) & 1) {
				int t = q.back(); q.pop_back();
				q.push_front(t ^ q.back());
				q.pop_back();
			} else {
				int t = q.front(); q.pop_front();
				q.push_back(t ^ q.front());
				q.pop_front();
			}
		}
		for (int i = 0; i < m; i++) {
			if (b[i] != q[i]) return false;
		}
		return true;
	};
	int ans = -1;
	for (int i = 0; i < (1 << d); i++) {
		if (check(i)) {
			ans = i;
			break;
		}
	}
	if (ans == -1) {
		putchar('N');
		putchar('o');
		putchar('\n');
	} else {
		putchar('Y');
		putchar('e');
		putchar('s');
		putchar('\n');
		for (int i = 0; i < d; i++) {
			printcs(((ans >> i) & 1) + 1);
		}
		putchar('\n');
	}
}
//bool check(vector<int> a, const vector<int>& b) {
//	if (a.size() < b.size()) return false;
//	stack<int> s;
//	int cnt = a.size() - b.size();
//	while (cnt--) {
//		if (s.size() > 1) {
//			int t = s.top(); s.pop();
//			a.push_back(s.top() ^ t);
//			s.pop();
//		} else {
//			int t = a.back(); a.pop_back();
//			s.push(t ^ a.back()); a.pop_back();
//		}
//	}
//	stack<int> s2;
//	while (s.size()) s2.push(s.top()), s.pop();
//	while (s2.size()) a.insert(a.begin(), s2.top()), s2.pop();
//	return a == b;
//}
//void solve1() {
////	cerr << -1 << endl;
//	int n, m, s0 = 0, s1 = 0;
//	read(n), read(m);
//	vector<int> a(n), b(m);
//	for (int& i : a) read(i), s0 ^= i;
//	for (int& i : b) read(i), s1 ^= i;
//	if (s0 != s1) {
//		putchar('N');
//		putchar('o');
//		putchar('\n');
//		return;
//	}
////	const int d = a[0] ^ b[0];
////	if (d == 0) {
//		if (check(a, b)) {
//			putchar('Y');
//			putchar('e');
//			putchar('s');
//			putchar('\n');
//			return;
//		}
////	}
//	for (int i = 3; i + 3 <= n; i++) {
//		int tmp = n - (i + 3);
//		if ((a[i] ^ a[i + 1] ^ a[i + 2]) == 0 && (tmp & -tmp) == 0) {
//			auto tmp = a;
//			tmp.erase(tmp.begin() + i, tmp.begin() + i + 3);
//			if (check(tmp, b)) {
//				putchar('Y');
//				putchar('e');
//				putchar('s');
//				putchar('\n');
//				return;
//			}
//		}
//	}
//	putchar('N');
//	putchar('o');
//	putchar('\n');
//	return;
//}
int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t;
	read(c), read(t);
//	if (7 <= c && c <= 11) while(t--) solve1();
//	else 
	while (t--) solve();
	return 0;
}
