#include <bits/stdc++.h>
using namespace std;

const int N = 10;

int n = 9, a[N];

int main() {
	assert(freopen("perm.in", "w", stdout));
	for (int i = 0; i < n; ++i) {
		a[i] = i;
	}
	cout << "0 362880\n";
	do {
		cout << n << "\n";
		for (int i = 0; i < n; ++i) {
			cout << a[i] << " \n"[i == n - 1];
		}
	} while (next_permutation(a, a + n));
	return 0;
}
