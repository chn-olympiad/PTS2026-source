#include <iostream>
#include <fstream>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;
mt19937 Rand(time(0));

ofstream fout("perm.in");

int main() {
	int c = 0, t = 10;
	fout << c << ' ' << t << '\n';
	while (t--) {
		int n = Rand() % 30000 + 1, f = 1e6, a[100000];
		fout << n << '\n';
		for (int i = 0; i < n; i++)
			a[i] = n - i - 1;
		while (f--) {
			int l = Rand() % n, r = Rand() % n;
			swap(a[l], a[r]);
		}
		for (int i = 0; i < n; i++)
			fout << a[i] << ' ';
		fout << '\n';
	}
	return 0;
}