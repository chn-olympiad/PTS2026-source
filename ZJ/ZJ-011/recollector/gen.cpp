#include <bits/stdc++.h>
#define INF 0x3f3f3f3f
#define INF_LL 0x3f3f3f3f3f3f3f3f
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 5000 + 5, P = 998244353, V = 5000;

mt19937 rd(chrono::steady_clock().now().time_since_epoch().count());
mt19937_64 rdll(chrono::steady_clock().now().time_since_epoch().count());

ll rnd(ll l, ll r) {
	return (rdll() % (r - l + 1)) + l;
}

int main() {
	assert(freopen("recollector.in", "w", stdout));
	
	cin.tie(0), cout.tie(0);
	ios::sync_with_stdio(0);

	int c = 0, T = 5;
	cout << c << ' ' << T << '\n';
	while (T--) { 
		int n = 5000;
		cout << n << '\n';
		int b1 = 2500, b2 = 2499;
		int s1 = 2, s2 = s1 + b1;
		cout << 1 << ' ' << s1 << '\n';
		for (int i = s1 + 1; i < s1 + b1; ++i) {
			cout << i - 1 << ' ' << i << '\n';
		}
		for (int i = s2; i < s2 + b2; ++i) {
			cout << 1 << ' ' << i << '\n';
		}
	}

	return 0;
}