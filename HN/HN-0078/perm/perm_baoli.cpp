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
vector <node> c; 
int f[N]; 
void solve(int l, int r, const int &n) {
	if(l == r) {
		w0 = l;
		return; 
	}
	int mid = l + r >> 1; 
	if(w0 <= mid) {
		int pv = query(0, mid); 
		if(mid != w0) f[mid] = pv; 

		solve(l, mid, n); 
		int i = mid; 
		while(i < r) {
			int v; 
			++i; 
			while(1) {
				if(i > r) return; 
				if(f[i] != -1) v = f[i]; 
				else v = query(0, i);
				if(v != pv) break; 
				i++; 
			}
			c.epbk({i, pv}); 
			pv = v; 
		}
	} else {
		solve(mid + 1, r, n); 

		int pv = f[mid + 1]; 
		int i = mid + 1; 
		while(i > l) {
			int v; 
			i--; 
			while(1) {
				if(i < l) return; 
				v = f[i]; 
				if(v != pv) break; 
				i--; 
			}
			c.epbk({i, pv}); 
			pv = v; 
		}
	}
}
std::vector<int> perm(int n) {
	vector <int> ans(n, -1); 
	fcr(i, 0, n) f[i] = -1; 
	w0 = -1; 
	f[0] = n; 
	// if(TASKID == 9 || TASKID == 10) {
	// 	w0 = 
	// }
	fcr(i, 1, n) {
		f[i] = query(i, n - 1); 
		if(f[i] == 0) {
			w0 = i - 1; 
			f[i] = -1; 
			break; 
		}
	}
	if(w0 == -1) w0 = n - 1; 
	c.clear(); 
	solve(0, n - 1, n); 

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