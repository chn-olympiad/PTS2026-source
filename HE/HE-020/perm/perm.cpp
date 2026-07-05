#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N = 3e4 + 10;
int c;
int pre[N], suf[N], p[N], tmp[N], cnt;
bool b[N], d[N];
struct per{
	int mx, id;
	bool operator < (const per &tmp) const {
		return mx > tmp.mx;
	}
};
vector<per> vec;
vector<int> q;
void init(int c, int t) {
	return;
}
vector<int> perm(int n) {
	vec.clear();
	q.clear();
	cnt = 0;
	for(int i = 0; i <= n; i ++) d[i] = b[i] = 0;
	int l, r;
	for(int i = 0; i <= n; i ++) suf[i] = pre[i] = 0;
	suf[0] = pre[n - 1] = 0;
	l = 0;
	int pos = 0;
	for(r = n - 2; r >= 0; r --) {
		suf[r + 1] = query(l, r);
		if(suf[r + 1] == 0) {
			pos = r + 1;
			break;
		}
	}
	r = n - 1;
	for(l = 1; l <= pos; l ++) {
		pre[l - 1] = query(l, r);
		if(pre[l - 1] == 0) break;
	}
	for(int i = 0; i <= n - 1; i ++) {
		if(i == 0 || pre[i] != pre[i - 1]) {
			p[i] = pre[i];
			b[pre[i]] = 1;
			d[i] = 1;
		}
	}
	for(int i = n - 1; i >= 0; i --) {
		if(i == n - 1 || suf[i] != suf[i + 1]) {
			p[i] = suf[i];
			b[suf[i]] = 1;
			d[i] = 1;
		}
	}
	for(int i = 0; i < n; i ++) {
		if(!b[i]) tmp[++ cnt] = i;
	}
	for(int i = 0; i < n; i ++) {
		if(!d[i]) vec.push_back({max(pre[i], suf[i]), i});
	}
	sort(vec.begin(), vec.end());
	for(auto x : vec) {
		p[x.id] = tmp[cnt];
		cnt --;
	}
	for(int i = 0; i < n; i ++) q.push_back(p[i]);
	return q;
}
 
