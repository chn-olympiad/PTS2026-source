#include <bits/stdc++.h>
#include "starmap.h"
#define fi first
#define se second
#define pb push_back
#define rep(i, a, b) for(int i = (a); i <= (b); i ++)
#define qep(i, a, b) for(int i = (a); i >= (b); i --)
using namespace std;

const int N = 505;
int C, T, a[N], ans;
vector <int> g[N];
map <pair<int, int>, bool> has;

void add(int u, int v) {
	g[u].pb(v); g[v].pb(u);
	has[{u, v}] = 1; has[{v, u}] = 1;
}

void init(int c, int t) {
	C = c; T = t;
	srand(time(0));
    return;
}

bool check(vector <int> v, int k) {
	int now = 0;
	rep(i, 0, k - 1) 
		rep(j, i + 1, k - 1) 
			if(has[{v[i], v[j]}]) now ++;
	int nxt = k * (k - 1) / 2 - now;
	if(nxt > now) {
		rep(i, 0, k - 1) 
			rep(j, i + 1, k - 1) {
				has[{v[i], v[j]}] ^= 1;
				has[{v[j], v[i]}] ^= 1;
			}
		ans += (nxt - now); 
		return 1;
	}
	else return 0;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    has.clear(); 
	rep(i, 1, n) g[i].clear(), a[i] = i;
	rep(i, 0, m - 1) add(u[i], v[i]);
	ans = m;
	vector <vector<int> > s;
	double st = clock();
	
	while(p && ((int)(clock() - st) < int(5500.0 / T))) {
		vector <int> tmp;
		random_shuffle(a + 1, a + n + 1);
		rep(i, 1, k) tmp.pb(a[i]);
		if(check(tmp, k)) s.push_back(tmp), p --;
	}
	
	report(ans);
	for(auto &i : s) invert(i);
}
