#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 5;
#define pp pop_back
#define pb push_back
#define eb emplace_back
#define bk(x) x.back()
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
#define debug(x) cerr << #x << "=" << x << endl

/*
mt19937 myrand;
int rd(int l, int r) {
	return myrand() % (r - l + 1) + l;
}
*/


int id = 0;

void init(int c, int t) {
	id = c;
//	myrand = mt19937((unsigned long long)new char);
    return;
}
//编号 0 ~ n - 1 

map<pair<int, int>, int> mp;
int qry(int l, int r) {//[l, r)
	if (mp.count(make_pair(l, r))) return mp[make_pair(l, r)];
//	printf("{%d, %d}\n", l, r);
	return mp[make_pair(l, r)] = query(l, r);
} 


int fa[N] = {0};
void initDSU(int n) {
	for (int i = 0; i <= n; i++) fa[i] = i;
}
int fnd(int x) {
	return fa[x] == x ? fa[x] : fa[x] = fnd(fa[x]);
}
void unn(int x, int y) {
	fa[fnd(x)] = fnd(y);	
}

int p[N] = {0};
void upd(int l, int r, int vl, int vr, int n) {
	
//	for (int i = l; i <= r && vl <= vr; i++) if (p[i] == -1) p[i] = vl++;
//	  return;

//	fprintf(stderr, "l=%d, r=%d, vl=%d, vr=%d, n=%d\n", l, r, vl, vr, n);
	
	int cur = (p[l] == -1 ? l : fnd(l) + 1);
	while (cur <= r && vl <= vr) {
		p[cur] = vl++;
		if (cur > 0 && p[cur - 1] != -1) unn(cur - 1, cur);
		if (cur < n - 1 && p[cur + 1] != -1) unn(cur, cur + 1);
		cur = fnd(cur) + 1; 
	}
}

vector<int> perm(int n) {
	mp.clear();
	mp[make_pair(0, n - 1)] = n;
	for (int i = 0; i < n; i++) p[i] = -1;
	initDSU(n);
	vector<int> vec;
	int l = 0, r = n - 1, pos = 0;
	while (true) {
		int x = qry(l, n - 1);
		int y = qry(0, r);
		if (x) vec.pb(x);
		if (y) vec.pb(y);
		if (x == 0) {
			pos = l - 1;
			break;
		} 
		if (y == 0) {
			pos = r + 1;
			break;
		}
	//	printf("l=%d, r=%d, x=%d, y=%d\n", l, r, x, y); 
		l++, r--;
	}
//	printf("pos=%d\n", pos);
	for (int i = l + 1; i <= pos; i++) vec.pb(qry(i, n - 1));
	for (int i = pos; i <= r - 1; i++) vec.pb(qry(0, i));
	sort(all(vec));
	vec.erase(unique(all(vec)), vec.end());
	
	//cerr << pos << endl;
	
//	for (auto i: vec) cerr << i<<",";
//	cerr << endl; 
	
//	debug(n);
//	debug(l);
	int L = pos, R = pos;
	//当前 0 在 [L, R]
	upd(L, R, 0, 0, n);
	int res = 1, j = 0;
	while (L > 0 || R < n - 1) {
		while (vec[j] < res) j++;
		int cur = vec[j];
		
	//	cur = qry(L, R);
		
		upd(L, R, res, cur - 1, n);
	//	fprintf(stderr, "L=%d, R=%d, res=%d, cur=%d\n", L, R, res, cur);
		int x = qry(L, n - 1);
		if (x == cur) {//[0, L) 中 
		//	assert(qry(0, R) != cur);
		//	assert(L > 0); 
			l = L - 1;
			while (qry(l, n - 1) == cur) l--;
			upd(l, l, cur, cur, n);
			L = l;
			res = cur + 1;
		} 
		else {//(R, n) 中 
	//		assert(qry(L, n - 1) != cur);
		//	assert(R < n - 1);
			r = R + 1;
			while (qry(0, r) == cur) r++;
			upd(r, r, cur, cur, n);
			R = r;
			res = cur + 1;
		}
	} 
	if (res < n) upd(0, n - 1, res, n - 1, n);
 	vector<int> ans;
 	for (int i = 0; i < n; i++) ans.pb(p[i]);
 //	debug(cnt);
    return ans;
}
