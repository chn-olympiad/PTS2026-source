#include <bits/stdc++.h>
#include "perm.h"
#define mp(x, y) make_pair((x), (y))
using namespace std;
const int N = 3e4 + 5;
int ans[N], st[N], top;
map <pair <int, int>, int> m;
void init(int c, int t) {
    memset(ans, -1, sizeof ans);
	m.clear();
	return;
}
std::vector<int> perm(int n) {
    m[mp(0, n - 1)] = n;
	int l = 0, r = n - 1, mid, xres, yres = 1;
	while (l <= r){
		mid = l + r >> 1;
		int res; 
		if (!m.count(mp(l, mid))){
			res = query(l, mid);
			m[mp(l, mid)] = res;
		} else {
			res = m[mp(l, mid)];
		}
		if (res >= 1){
			r = mid - 1, xres = yres = mid;
		} else {
			l = mid + 1;
		}
	}
	ans[yres] = 0;
	int res; 
	if (!m.count(mp(0, yres))){
		res = query(0, yres);
		m[mp(0, yres)] = res;
	} else {
		res = m[mp(0, yres)];
	}
	int p = res;
	for (int i = 1; i < n; ++i){
		int x = p, y = 0;
		if (p <= i){
			int res; 
			if (!m.count(mp(0, yres))){
				res = query(0, yres);
				m[mp(0, yres)] = res;
			} else {
				res = m[mp(0, yres)];
			}
			x = res;
		}
		if (x > i){
			int l = 0, r = xres - 1, rres = 0; 
			while (l <= r){
				mid = l + r >> 1;
				int res; 
				if (!m.count(mp(mid, yres))){
					res = query(mid, yres);
					m[mp(mid, yres)] = res;
				} else {
					res = m[mp(mid, yres)];
				}
				if (res > i){
					l = mid + 1, rres = mid, y = res;
				} else {
					r = mid - 1;
				}
			}
			for (int j = xres - 1; j > rres; --j){
				st[++top] = j;
			}
			xres = rres;
			ans[xres] = i;
		} else {
			int l = yres + 1, r = n - 1, rres = 0; 
			while (l <= r){
				mid = l + r >> 1;
				int res; 
				if (!m.count(mp(xres, mid))){
					res = query(xres, mid);
					m[mp(xres, mid)] = res;
				} else {
					res = m[mp(xres, mid)];
				}
				if (res > i){
					r = mid - 1, rres = mid, y = res;
				} else {
					l = mid + 1;
				}
			}
			for (int j = yres + 1; j < rres; ++j){
				st[++top] = j;
			}
			yres = rres;
			ans[yres] = i;
		}
		if (i + 1 <= y){
			for (int j = i + 1; j < y; ++j){
				ans[st[top--]] = j;
			}
			i = y - 1;
		}
		p = x;
	}
	vector <int> vt;
	for (int i = 0; i < n; ++i){
		vt.push_back(ans[i]);
	}
    return vt;
}
