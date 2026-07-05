#include "perm.h"
#include<bits/stdc++.h>

using namespace std;

void init(int c, int t) {
    return;
}

vector<pair<int, int> > p;
bool b[300010];
vector<int> a;

std::vector<int> perm(int n) {
	a.clear(); for(int i = 0; i < n; i ++) a.push_back(0);
	int l = 0, r = n - 1;
	while(l < r){
		int mid = l + r >> 1;
		if(query(0, mid) == 0) l = mid + 1;
		else r = mid;
	}
	int lk = -1;
	p.clear();
	for(int i = 1; i < n; i ++) b[i] = 1;
	for(int i = n - 2; i >= l; i --){
		int k = query(0, i);
		if(k == lk){
			p.push_back({k, i + 1});
		} else {
			b[k] = 0;
			a[i + 1] = k;
			lk = k;
		}
	}
	lk = -1;
	for(int i = 1; i <= l; i ++){
		int k = query(i, n - 1);
		if(k == lk){
			p.push_back({k, i - 1});
		} else {
			b[k] = 0;
			a[i - 1] = k, lk = k;
		}
	}
	sort(p.begin(), p.end(), greater<pair<int, int> >());
	for(int i = n - 1, j = 0; ~i; i --) if(b[i]){
		a[p[j ++].second] = i;
	}
    return a;
}