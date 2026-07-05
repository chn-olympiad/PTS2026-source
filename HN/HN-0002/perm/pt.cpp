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
	system("g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static");
	system("g++ -o gen gen.cpp");
	L(i, 1, 10000) {
		system("./gen > perm.in; ./perm < perm.in > perm.out");
		if (system("diff -Z perm.out perm.ans")) {
			cout << "WA on test " << i << '\n';
			exit(0);
		}
		cout << "AC on test " << i << '\n';
	}
	cout << "OK!\n";
	return 0;
}
