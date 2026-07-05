#include "starmap.h"

#include <bits/stdc++.h>

//#define int long long

#define PII pair<int, int>

#define mkp make_pair

using namespace std;

const int N = 20;

int e[N][N];
vector<vector<int> > chosen, ret;
int ans = 0;
int len;

void init(int c, int t) {
	return;
}

void cls(int ls_sz) {
	for (int i = 1; i <= ls_sz; ++i) {
		fill(e[i] + 1, e[i] + ls_sz + 1, 0);
	}
}

void calc(int ls_sz) {
	int cnt = 0;
	for (int i = 1; i <= ls_sz; ++i) {
		for (int j = 1; j <= ls_sz; ++j) {
			cnt += e[i][j];
		}
	}
	if (cnt > ans) {
		ans = cnt;
		ret = chosen;
	}
}

void do_work(vector<int> clust) {
	for (int i = 0; i < clust.size(); ++i) {
		for (int j = 0; j < i; ++j) {
			e[i][j] ^= 1;
		}
	}
} 

void dfs(int avg, int res) ;

void choose_cluster(vector<int> clust, int chosen_size, int stp, int avg, int p) {
	if (p <= 0) return;
	if (stp == len + 1) {
		if (chosen_size == avg) {
			do_work(clust);
			chosen.push_back(clust);
			dfs(avg, p - 1);
			do_work(clust);
			chosen.pop_back();
		}
		return;
	}	
	clust.push_back(stp);
	chosen_size++;
	choose_cluster(clust, chosen_size, stp + 1, avg, p);
	clust.pop_back();
	chosen_size--;
	choose_cluster(clust, chosen_size, stp + 1, avg, p);
}

void dfs(int avg, int res) {
	calc(len);
	if (res <= 0) return;
	vector<int> empt;
	choose_cluster(empt, 0, 1, avg, res);
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    cls(n);
    len = n;
    auto u_it = u.begin();
    auto v_it = v.begin();
    for (; u_it != u.end() && v_it != v.end(); ++u_it, ++v_it) {
    	e[*u_it][*v_it] = 1;
    	e[*v_it][*u_it] = 1;
	}
	chosen.clear();
	ans = 0;
	ret.clear();
	dfs(k, p);
	for (auto k : ret) {
		invert(k);
	}
	report(ans);
}
