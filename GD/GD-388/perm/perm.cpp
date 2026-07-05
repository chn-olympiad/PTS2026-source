#include <algorithm>
#include <iostream>
#include <cstdio>
#include <vector>
#include <cmath>
#include <map>
#include "perm.h"
#define LL long long 
//#define int long long

using namespace std;

int read() {
	int k = 0, kk = 1;
	char c = getchar();
	while (c < '0' || c > '9') {
		if (c == '-')
			kk = -1;
		c = getchar();
	}
	while ('0' <= c && c <= '9') {
		k = k * 10 + c - '0';
		c = getchar();
	}
	return k * kk;
}

void write(int x) {
	if (x < 0)
		putchar('-'), x = -x;
	int st[52], top = 0;
	while (x) 
		st[++ top] = x % 10, x /= 10;
	do {
		putchar(st[top -- ] + '0');
	} while (top > 0);
}

const int N = 3e4 + 10;

int pos[N];
int st[N], top;
int sub;
map<pair<int, int>, int> mp;

void init(int c, int t) {
	if (c == 9 || c == 10)
		sub = 1;
	return;
}

int ask(int l, int r) {
	pair<int, int> p = make_pair(l, r);
	return mp.count(p)? mp[p] : (mp[p]) = query(l, r);
}

vector<int> perm(int n) {
	mp.clear();
	for (int i = 1; i <= n; i ++ )
		pos[i] = -1;
	vector<int> ans(n, -1);
	top = 0;
	
	//0
	int l = 0, r = n - 1, pos0 = -1;
	if (sub == 1) 
		l = r = pos0 = 0;
	else {
		while (l <= r) {
			int mid = (l + r) >> 1;
			if (ask(0, mid) == 0)
				l = mid + 1;
			else
				r = mid - 1, pos0 = mid;
		}
	}
	ans[pos0] = 0, pos[0] = pos0;
	
	l = r = pos0;
	int nxt = 1;
	while (nxt < n) {
 		int pd = (ask(0, r) > nxt); // pd->1 l   pd->0 r
		int res = -1;
		if (pd) {
			int ll = 0, rr = l - 1;
			if (ask(rr, r) > nxt)
				ll = rr + 1, res = rr;
			while (ll <= rr) {
				int mid = (ll + rr) >> 1;
				if (ask(mid, r) > nxt)
					ll = mid + 1, res = mid;
				else
					rr = mid - 1;
			}
		} else {
			int ll = r + 1, rr = n - 1;
			if (ask(l, ll) > nxt)
				rr = ll - 1, res = ll;
			while (ll <= rr) {
				int mid = (ll + rr) >> 1;
				if (ask(l, mid) > nxt)
					rr = mid - 1, res = mid;
				else
					ll = mid + 1;
			}
		}
		ans[res] = nxt, pos[nxt] = res;
		if (res < l) {
			for (int i = res + 1; i < l; i ++ )
				if (ans[i] == -1)
					st[++ top] = i;
			l = res;
		} if (res > r) {
			for (int i = r + 1; i < res; i ++ )
				if (ans[i] == -1)
					st[++ top] = i;
			r = res;
		}
		int t = ask(l, r);
		if (t >= n)
			break;
		for (int i = nxt + 1; i < t; i ++ )
			if (pos[i] == -1) {
				int x = st[top -- ];
				pos[i] = x, ans[x] = i;
			}
		nxt = t;
	}
	
	vector<int> v;
	for (int i = 0; i < n; i ++ )
		if (pos[i] == -1)
			v.push_back(i);
	int tot = 0;
	for (int i = 0; i < n; i ++ )
		if (ans[i] == -1)
			ans[i] = v[tot ++ ];
			
	return ans;
}

//grader.cpp -o perm -std=gnu++14 -O2 -static
