#include <bits/stdc++.h>
#include "perm.h"
using namespace std; 
#define fer(i, a, b, args...) for(int i = (a), ##args; i <= (b); i++)
#define fel(i, a, b, args...) for(int i = (a), ##args; i >= (b); i--)
#define fcr(i, a, b, args...) for(int i = (a), ##args; i < (b); i++)
#define fcl(i, a, b, args...) for(int i = int(a) - 1, ##args; i >= (b); i--)
template <typename T> void chmax(T &x, T y) { if(y > x) x = y; }
template <typename T> void chmin(T &x, T y) { if(y < x) x = y; }
using LL = long long; 
constexpr int N = 2e5 + 10; 
#define fi first
#define se second
#define epbk push_back
int TASKID; 
void init(int c, int t) {
	TASKID = c; 
}
int fa[N]; 
int found(int x) {
	if(x == fa[x]) return x; 
	return fa[x] = found(fa[x]); 
}
struct node {
	int x, v; 
	bool operator < (const node &ot) const {
		return v < ot.v; 
	}
};
int w0; 
int f[N]; 
std::vector<int> perm(int n) {
	vector <int> ans(n, -1); 
	vector <node> c; 
	w0 = -1; 
	f[0] = n; 
	fcr(i, 1, n) {
		f[i] = query(i, n - 1); 
		if(f[i] == 0) {
			w0 = i - 1; 
			break; 
		}
	}
	if(w0 == -1) w0 = n - 1; 

	fcl(i, w0, 0) {
		if(f[i] != f[i + 1]) {
			c.epbk({i, f[i + 1]}); 
		}
	}
	fcr(i, w0, n) {
		if(i == n - 1) f[i] = n; 
		else f[i] = query(0, i); 
		if(i > w0 && f[i] != f[i - 1]) {
			c.epbk({i, f[i - 1]}); 
		}
	}

	sort(c.begin(), c.end()); 

	fer(i, 0, n) fa[i] = i; 
	ans[w0] = 0; 
	fa[w0] = w0 + 1; 
	int l = w0, r = w0; 
	int pv = 0; 
	for(auto const &t : c) {
		int x = t.x, v = t.v; 

		fer(i, pv + 1, v - 1) {
			int x = found(l); 
			assert(x <= r); 
			ans[x] = i; 
			fa[x] = found(x + 1); 
		}

		chmin(l, x); 
		chmax(r, x); 

		ans[x] = v; 
		fa[x] = found(x + 1); 
		pv = v; 
	}

	fer(i, pv + 1, n - 1) {
		int x = found(l); 
		assert(x <= r); 
		ans[x] = i; 
		fa[x] = found(x + 1); 
	}
	// fcr(i, 0, n) cout << ans[i] << " \n"[i == n - 1]; 
	return ans; 
}