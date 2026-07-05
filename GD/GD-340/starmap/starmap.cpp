#include "starmap.h"
#include <bits/stdc++.h>

void init(int c, int t) {
}

const int N = 500 + 7;

bool f[N][N];
using T = std::vector<int>;
std::vector<T> op;
void oper(const T& a) {
	for (int i = 0; i < a.size(); ++i)
		for (int j = i + 1; j < a.size(); ++j)
			f[a[i]][a[j]] ^= 1;
	op.emplace_back(a);
}

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	for (int i = 1; i <= n; ++i)
		for (int j = i + 1; j <= n; ++j)
			f[i][j] = 0;
	for (int i = 0; i < m; ++i) {
		if (u[i] > v[i])
			std::swap(u[i], v[i]);
		f[u[i]][v[i]] = 1;
	}
	op.clear();
	if (k == 3) {
		for (int i = 2; i < n; ++i)
			for (int j = 1; j < i; ++j)
				if (!f[j][i])
					oper(std::vector<int>{j, i, n});
		for (int i = 1, a = 0; i < n; ++i) {
			if (f[i][n])
				continue;
			if (a)
				oper(std::vector<int>{a, i, n}), a = 0;
			else
				a = i;
		}
	} else {
		for (int i = 2; i <= n - k + 2; ++i) {
			for (int j = 1; j < i; ++j)
				if (!f[j][i]) {
					std::vector<int> p(k);
					p[0] = j;
					for (int x = i, y = 1; y < k; ++x, ++y)
						p[y] = x;
					oper(p);
				}
		}
		for (int i = n - k + 3; i < n; ++i) {
			std::vector<int> v;
			for (int j = 1; j < i; ++j)
				if (!f[j][i]) {
					v.push_back(j);
					if (v.size() == k - 1) {
						v.push_back(i);
						oper(v);
						v.back() = n;
						oper(v);
						v.clear();
					}
				}
			if (k - (n - i) <= v.size()) {
				int c = k - v.size();
				for (int j = i, x = 0; x < c; ++j, ++x)
					v.push_back(j);
				oper(v);
				for (int j = k - c; j < k; ++j)
					++v[j];
				oper(v);
			} else if (k - (n - i) == 3 && v.size() == 2) {
				for (int j = i; j <= n; ++j)
					v.push_back(j);
				oper(v);
			}
		}
	}
	
	int res = 0;
	for (int i = 1; i <= n; ++i)
		for (int j = i + 1; j <= n; ++j)
			res += f[i][j];
	report(res);
	for (const T& a : op)
		invert(a);
}
