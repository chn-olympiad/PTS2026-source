#include <algorithm>
#include <iostream>
#include <cstdio>
#include <vector>
#include <cmath>
#include "starmap.h"
#define LL long long
//#define int long long

using namespace std;

int read() {
	int k = 0, kk = 1;
	char c = getchar();
	while (c < '0' || c > '9') {
		if (c == '-')
			kk = -1;
		c = getchar();
	}
	while ('0' <= c && c <= '9') {
		k = k * 10 + c - '0';
		c = getchar();
	}
	return k * kk;
}

void write(int x) {
	if (x < 0)
		putchar('-'), x = -x;
	int st[52], top = 0;
	while (x)
		st[++ top] = x % 10, x /= 10;
	do {
		putchar(st[top -- ] + '0');
	} while (top);
}

const int N = 520;

int a[N][N];
int ans;

void init(int n, int c) {
	return;
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	for (int i = 0; i < m; i ++ )
		a[u[i]][v[i]] = a[v[i]][u[i]] = 1;
	dfs(0, k, p);
}
