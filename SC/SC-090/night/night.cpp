#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <cstring>
#include <cstdio>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
#define FILENAME "night"

const int N = 250 + 10;
const int P = 998244353;

i64 ksm(i64 a, i64 x) {
	if(a == 0) return 0;
	if(a == 1 || x == 0) return 1;
	i64 res = ksm(a, x >> 1) % P;
	return x & 1 ? res * res % P * a % P : res * res % P;
}

int n, m; 
string s;
int a[N], b[N];

struct deque {
	int val[N << 2], l = N, r = N - 1;
	void clear() {return l = N, r = N - 1, void();}
	void push_l(int x) {return val[--l] = x, void();}
	void push_r(int x) {return val[++r] = x, void();}
	void pop_l() {return ++l, void();}
	void pop_r() {return --r, void();}
	int L() {return val[l];}
	int R() {return val[r];}
	int size() {return r - l + 1;}
	bool check() {
		for(int i = 1; i <= m; i++) {
			if(b[i] != val[i + l - 1]) return false;
		}
		return true;
	}
} dq;

void init() {
	
	return void();
}

void solve() {
	cin >> n >> m;
	for(int i = 1; i <= n; i++) cin >> a[i];
	for(int i = 1; i <= m; i++) cin >> b[i];
	int op = n - m;
	if(!op) {
		bool equal = 1;
		for(int i = 1; i <= n; i++) if(a[i] != b[i]) equal = 0;
		cout << (equal ? "Yes\n\n" : "No\n");
	} else {
		if(m == 1) {
			int tmp = 0;
			for(int i = 1; i <= n; i++) tmp ^= a[i];
			if(tmp == b[1]) {
				cout << "Yes\n";
				for(int i = 1; i <= op; i++) cout << "1 ";
				cout << '\n';
			} else {
				cout << "No\n";
			}
			return void();
		}
		if(op >= 16) {
			int t1 = 0, t2 = 0;
			for(int i = 1; i <= n; i++) t1 ^= a[i];
			for(int i = 1; i <= m; i++) t2 ^= b[i];
			if(t1 == t2) {
				cout << "Yes\n";
				for(int i = 1; i <= op; i++) cout << "1 ";
				cout << '\n';
			} else {
				cout << "No\n";
			}
			return void();
		}
		// cout << "op: " << op << '\n';
		for(int S = 0; S < (1 << op); S++) {
			dq.clear();
			for(int i = 1; i <= n; i++) dq.push_r(a[i]);
			for(int i = 0; i < op; i++) {
				if((1 << i) & S) {
					int tmp = dq.R();
					dq.pop_r();
					tmp ^= dq.R();
					dq.pop_r();
					dq.push_l(tmp);
				} else {
					int tmp = dq.L();
					dq.pop_l();
					tmp ^= dq.L();
					dq.pop_l();
					dq.push_r(tmp);
				}
			}
			if(dq.check()) {
				cout << "Yes\n";
				for(int i = 0; i < op; i++) cout << ((1 << i) & S ? 2 : 1) << ' ';
				cout << '\n';
				return void();
			}
		}
		cout << "No\n";
	}
	return void();
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
#ifdef FILENAME
	freopen(FILENAME ".in", "r", stdin);
	freopen(FILENAME ".out", "w", stdout);
#endif
	int c, T; cin >> c >> T;
	init();
	while(T--) solve();
	return 0;
}
// 25時、ナイトコードで。
// i love shinonome ena
// 10:56 为什么我不会 周围的人也都在睡觉啊喂
// T1 5e3 应该是平方做法 我怎么假了还不会
// 伤心
//