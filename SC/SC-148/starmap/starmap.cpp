#include "starmap.h"

#include <bits/stdc++.h>

using namespace std;

void init(int c, int t) {

	return;

}

int c[510][510];



vector<vector<int> > A;

vector<vector<int> > res, Ans;



int get(int n) {

	int ans = 0;

	for(int i = 1; i <= n; i++) {

		for(int j = i + 1; j <= n; j++) {

			ans += c[i][j];

		}

	}

	return ans;

}



int ans = 0;

void work(vector<int> v) {

	int k = v.size();

	for(int i = 0; i < k; i++) {

		for(int j = i + 1; j < k; j++) {

			c[v[i]][v[j]] ^= 1;

		}

	}

}



int cnt;



void dfs(int i, int n) {

	if(++cnt > 1000000) return;

	if(i > 6) {

		int t = get(n);

		if(t > ans) Ans = res, ans = t;

		return;

	}

	int t = get(n);

	for(auto v : A) {

		work(v);

		// if(get(n) < t) {

		// 	work(v);

		// 	continue;

		// }

		res.push_back(v);

		dfs(i + 1, n);

		work(v);

		res.pop_back();

	}

}



void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {

	for(int i = 1; i <= n; i++) for(int j = 1; j <= n; j++) {

		c[i][j] = 0;

	}

	for(int i = 0; i < m; i++) {

		c[u[i]][v[i]] = 1;

	}

	int U = (1 << n);

	A.clear();

	ans = 0;

	cnt = 0;

	for(int s = 0; s < U; s++) {

		vector<int> v;

		for(int j = 1; j <= n; j++) {

			if((s >> (j - 1)) & 1) v.push_back(j);

		}

		if((int)v.size() == k) A.push_back(v);

	}

	dfs(1, n);

	report(ans);

	for(auto v : Ans) invert(v);

}

