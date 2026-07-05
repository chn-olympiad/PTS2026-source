#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 10;
#define pp pop_back
#define pb push_back
#define eb emplace_back
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
#define debug(x) cerr << #x << "=" << x << endl

mt19937 myrand;
int rd(int l, int r) {
	return myrand() % (r - l + 1) + l;
} 

void init(int c, int t) {
	myrand = mt19937((unsigned long long)new char);
    return;
}

bitset<N> mtr[N];

int n, m, k, p;

vector<int> fnd() {
	vector<int> ans;
	bitset<N> vis;
	for (int T = 0; T < k; T++) {
		
		if (T == 0) {
			int mn = 2e9, id = 0;
			for (int i = 1; i <= n; i++)	
				if (mn > (int)mtr[i].count())
					mn = (int)mtr[i].count(), id = i;	
			id = rd(1, n); 
			ans.pb(id);
			vis.set(id);
			continue;
		}
		int mn = 2e9, mn2 = 2e9;
		vector<int> v;
		for (int i = 1; i <= n; i++) 
			if (!vis[i]) {
				int cc = (mtr[i] & vis).count();
				int cc2 = (int)mtr[i].count();
				if (cc < mn || (cc == mn && cc2 < mn2)) {
					v.clear(); 
					mn = cc, mn2 = cc2; 
					v.pb(i);
				}
				else if (cc == mn && cc2 == mn2) {
					v.pb(i);
				}
			}
		int x = v[rd(0, sz(v) - 1)];
		ans.pb(x);
		vis.set(x);
	} 
	
/*	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) cout << mtr[i][j];
		cout << endl;
	}*/
	/*
	printf("[");
	for (auto i: ans) printf("%d,", i);
	printf("]\n");
	*/
	return ans;
}

int upd(vector<int> &v) {
	bitset<N> tmp;
	for (int i = 0; i < sz(v); i++) tmp[v[i]] = 1;
	int ans = 0;
	for (int i = 0; i < sz(v); i++) {
		ans -= mtr[v[i]].count();
		tmp[v[i]] = 0;
		mtr[v[i]] ^= tmp;
		tmp[v[i]] = 1; 
		ans += mtr[v[i]].count();
	}
//	cout << "added=" << ans << endl; 
	return ans;
}

void starmap(int _n, int _m, int _k, int _p, vector<int> _u, vector<int> _v) {
	n = _n, m = _m, k = _k, p = _p;
	for (int i = 1; i <= n; i++) mtr[i].reset();
	for (int i = 0; i < m; i++) mtr[_u[i]][_v[i]] = mtr[_v[i]][_u[i]] = 1;
	
	
/*	debug(n);
	debug(m);
	debug(k);
	debug(p);*/
	
	int mx = (m << 1);
	vector<vector<int> > mxop; 
	for (int T = 0; T < 50; T++) {
		int res = (m << 1);
		vector<vector<int> > op;
		for (int j = 0; j < p; j++) {
			vector<int> v;
			int delta = -1, testcase = 0;
			while (delta < 0 && testcase < 3) {
				v = fnd();
				delta = upd(v);
				testcase++; 
				upd(v);
			}
		//	if (delta < 0) break;
			res += delta;
			upd(v);
			op.pb(v);
			
		//	debug(res); 
			if (res > mx) {
				mx = res;
				mxop = op;
			}
		}
	}
	
//	debug(mx);
	
	report(mx / 2);
	for (auto i: mxop) invert(i);
}
