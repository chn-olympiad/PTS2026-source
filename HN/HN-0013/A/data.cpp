#include <bits/stdc++.h>
#include <sys/time.h>
using namespace std;
int c, t = 10, n = 300;
int main() {
	freopen("test.in", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	timeval tm;
	gettimeofday(&tm, 0);
	mt19937 g(tm.tv_sec * 1000000ll + tm.tv_usec);
	cout << c << ' ' << t << '\n';
	while(t--) {
		vector<int> a(n);
		cout << n << '\n', iota(a.begin(), a.end(), 0), shuffle(a.begin(), a.end(), g);
		for(int i : a)
			cout << i << ' ';
		cout << '\n';
	}
	return 0;
}