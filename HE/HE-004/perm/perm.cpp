#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

int id , T;
void init(int c, int t) {
	id = c; T = t;
    return;
}
const int N = 1e5 + 10;
int p[N];
bitset<N> v;
vector<int> usf;

std::vector<int> perm(int n) {
	vector<int> ans;
	int l = 0 , r = n - 1;
	while(l < r) {
		int mid = (l + r) / 2;
		if(query(0 , mid)) r = mid;
		else l = mid + 1;
	}
	for(int i = 0;i < n;i ++) v[i] = 0;
	usf.clear();
	
	p[l] = 0; v[0] = 1;
	r = l;
	int val = 0;
	while(l || r < n - 1) {
		if(query(0 , r) > val + 1) {
			int L = 0 , R = l - 1 , lr = 0;
			while(L <= R) {
				int mid = (L + R) / 2;
				if(query(mid , r) > val + 1) L = mid + 1 , lr = mid;
				else R = mid - 1;
			}
			p[lr] = val + 1; v[val + 1] = 1; val = query(lr , r) - 1;
			for(int i = l - 1;i > lr;i --) usf.push_back(i);
			l = lr;
		}
		else {
			int L = r + 1 , R = n - 1;
			while(L < R) {
				int mid = (L + R) / 2;
				if(query(l , mid) > val + 1) R = mid;
				else L = mid + 1;
			}
			p[L] = val + 1; v[val + 1] = 1; val = query(l , L) - 1;
			for(int i = r + 1;i < L;i ++) usf.push_back(i);
			r = L;
		}
	}
	reverse(usf.begin() , usf.end());
	for(int i = 0;i < n;i ++) {
		if(!v[i]) p[usf.back()] = i , usf.pop_back();
	}
	for(int i = 0;i < n;i ++) ans.push_back(p[i]);
	return ans;
}
