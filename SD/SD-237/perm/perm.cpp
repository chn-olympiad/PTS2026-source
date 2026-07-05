#include <bits/stdc++.h>
#include "perm.h"
#define SZ(x) (int)(x).size()
#define ALL(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
using ull = unsigned long long;
using db = double;

bool flg;

void init(int c, int t) {
	flg = c == 9 || c == 10;
    return;
}

vector<int> perm(int n) {
	if (flg) {
		vector<int> ans(n, -1);
		set<int> s;
		for (int i = 1; i < n; i++) {
			s.insert(i);
		}
		ans[0] = 0;
		int cur = 1;
		int r = 0;
		while (r < n - 1) {
			r++;
			int x;
			while (r < n) {
				x = query(0, r);
				if (x > cur) break;
				r++;
			}
			ans[r] = cur;
			s.erase(r);
			auto it = s.upper_bound(0);
			for (int i = cur + 1; i < x && it != s.end(); i++) {
				ans[*it] = i;
				it = s.erase(it);
			}
			cur = x;
		}
		for (int i = 0; i < n; i++) {
			if (ans[i] == -1) ans[i] = cur++;
		}
		return ans;
	}
	int l = 0, r = n - 1;
	while (l < r) {
		int mid = (l + r) / 2;
		if (query(l, mid) != 0) r = mid;
		else l = mid + 1;
	}
	vector<int> ans(n, -1);
	set<int> s;
	for (int i = 0; i < n; i++) {
		if (i != l) s.insert(i);
	}
	ans[l] = 0;
	int cur = 1;
	while (l > 0 || r < n - 1) {
		if (r == n - 1) { // left
			l--;
			int x;
			while (l >= 0) {
				x = query(l, r);
				if (x > cur) break;
				l--;
			}
			auto it = s.lower_bound(l);
			for (int i = cur; i < x && it != s.end(); i++) {
				ans[*it] = i;
				it = s.erase(it);
			}
			cur = x;
		}
		else if (l == 0) { // right
			r++;
			int x;
			while (r < n) {
				x = query(l, r);
				if (x > cur) break;
				r++;
			}
			ans[r] = cur;
			s.erase(r);
			auto it = s.upper_bound(l);
			for (int i = cur + 1; i < x && it != s.end(); i++) {
				ans[*it] = i;
				it = s.erase(it);
			}
			cur = x;
		}
		else {
			if (query(0, r) > cur) { // left
				l--;
				int x;
				while (l >= 0) {
					x = query(l, r);
					if (x > cur) break;
					l--;
				}
				auto it = s.lower_bound(l);
				for (int i = cur; i < x && it != s.end(); i++) {
					ans[*it] = i;
					it = s.erase(it);
				}
				cur = x;
			}
			else { // right
				r++;
				int x;
				while (r < n) {
					x = query(l, r);
					if (x > cur) break;
					r++;
				}
				ans[r] = cur;
				s.erase(r);
				auto it = s.upper_bound(l);
				for (int i = cur + 1; i < x && it != s.end(); i++) {
					ans[*it] = i;
					it = s.erase(it);
				}
				cur = x;
			}
		}
	}
	for (int i = 0; i < n; i++) {
		if (ans[i] == -1) ans[i] = cur++;
	}
	return ans;
}
