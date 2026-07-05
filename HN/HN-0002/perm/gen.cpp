#include <bits/stdc++.h>

#define fir first
#define sec second

#define L(i, j, k) for (int i = (j); i <= (k); ++i)
#define R(i, j, k) for (int i = (j); i >= (k); --i)

#define mkp make_pair
#define epb emplace_back
#define All(a) begin(a), end(a)
#define mem(a, x) memset(a, x, sizeof(a))
#define sz(a) (int)(a.size())

using namespace std;

using ui = unsigned int;
using ll = long long;
using ull = unsigned long long;
using lll = __int128;
using ulll = unsigned __int128;

template<typename T>
void chkmin(T &x, T y) {
	if (x > y) x = y;
}
template<typename T>
void chkmax(T &x, T y) {
	if (x < y) x = y;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int n = 100;
	mt19937 rnd(random_device{}());
	cout << 0 << ' ' << 10 << '\n';
	L(_, 1, 10) {
		vector<int> p(n);
		L(i, 0, n - 1) p[i] = i;
		shuffle(All(p), rnd);
		cout << n << '\n';
		for (auto x : p) cout << x << ' ';
		cout << '\n';
	}
	return 0;
}
