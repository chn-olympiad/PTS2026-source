#include "starmap.h"
#include <queue>
#include <algorithm>
#include <iostream>
#include <cstring>
#include <set>
#include <ctime>
#include <random>
#include <cmath>
using namespace std;
const int N = 510;
const double eps = 1e-8;
struct Atri {
	int g[N][N], num, ind[N];
	vector<vector<int> > path;
	void f(vector<int> a) {
		for(int i = 0; i < a.size(); i ++)
			for(int j = i + 1; j < a.size(); j ++) {
				num -= g[a[i]][a[j]];
				if(g[a[i]][a[j]]) ind[a[i]] --, ind[a[j]] --;
				else ind[a[i]] ++, ind[a[j]] ++;
				g[a[i]][a[j]] ^= 1;
				num += g[a[i]][a[j]];
			}
		path.push_back(a);
	}
	bool operator > (const Atri &W) const {
		return num > W.num;
	}
} now, ans; 
mt19937 rnd(time(0));
int brand(int l, int r) {
	return rnd() % (r - l + 1) + l;
}
int p[N];
bool st[N];
vector<int> get(int n, int k) {
	int idx = 0;
	for(int i = 1; i <= n; i ++) {
		p[++ idx] = i;
	}
	shuffle(p + 1, p + idx + 1, rnd);
	vector<int> t;
	int cnt = 0;
	for(int i = 1; i <= k; i ++)
		t.push_back(p[i]);
	sort(t.begin(), t.end());
	return t;
}
void SA(int n, int k, int p) {
	now = ans;
	for(double T = 10; T >= eps; T = T * 0.95) {
		if(now.path.size() >= p - 4) break;
		auto t = get(n, k);
//		for(auto o : t)
//			cout << o << ' '; cout << '\n';
		now.f(t);
		int dlt = ans.num - now.num;
		if(dlt < 0 || brand(0, 100000) < 100000 * exp(-(double)dlt / T)) ans = now;
		if(now.path.size() >= p - 4) break;
	}
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    now.num = 0, now.path.clear();
    memset(now.g, 0, sizeof now.g);
    for(int i = 0; i < m; i ++)
    	now.g[u[i]][v[i]] = 1, now.g[v[i]][u[i]] = 1, now.ind[u[i]] ++, now.ind[v[i]] ++, now.num ++;
    ans = now;
    SA(n, k, p), SA(n, k, p), SA(n, k, p);
    report(ans.num);
//    cout << ans.path.size() << '\n';
    for(auto o : ans.path) invert(o);
}
