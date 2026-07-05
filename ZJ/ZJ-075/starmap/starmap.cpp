#include <iostream>
#include <vector>
#include <algorithm>
#include <bitset>
#include "starmap.h"
using namespace std;
void init(int c, int t) {
    return;
}
const int maxn = 200;
int a[maxn][maxn], maxx;
vector<int> b;
void dfs(int n, int x, int st) { // times
	int sum = 0;
	for (int i = 0; i < n; i++) {
		for (int j = i + 1; j < n; j++) {
			sum += a[i][j];
		}
	}
	if (sum > maxx) {
		maxx = sum;
	}
	if (x == 6) return ;
	for (int i = st; i < b.size(); i++) {
		for (int j = 0; j < n; j++) {
			if ((b[i] >> j) & 1) {
				for (int k = j + 1; k < n; k++) {
					if ((b[i] >> k) & 1) {
						a[j][k] ^= 1;
					}
				}
			}
		}
		dfs(n, x + 1, i + 1);
		
		for (int j = 0; j < n; j++) {
			if ((b[i] >> j) & 1) {
				for (int k = j + 1; k < n; k++) {
					if ((b[i] >> k) & 1) {
						a[j][k] ^= 1;
					}
				}
			}
		}
	}
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			a[i][j] = 0; 
		}
	}
	for (int i = 0; i < m; i++) {
		a[u[i] - 1][v[i] - 1] = 1;
	}
	b.clear();
	for (int i = 1; i < (1 << n); i++) {
		if (__builtin_popcount(i) == k) {
			b.push_back(i);
		}
	}
	maxx = -1;
	dfs(n, 1, 0);
	report(maxx);
	return ;
}

/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
./starmap
*/
