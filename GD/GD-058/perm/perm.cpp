#include "perm.h"
#include <queue>
#include <algorithm>
#include <cstring>
#include <set>
using namespace std;

void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
	vector<int> a(n, -1);
	int pos0 = -1;
	for(int i = 1, lst = -1; i < n; i ++) {
		int t = query(i, n - 1);
		if(t != lst) a[i - 1] = t;
		pos0 = i - 1;
		if(t == 0) break;
		lst = t;
	}
	for(int i = n - 2, lst = -1; i >= pos0; i --) {
		int t = query(0, i);
		if(t != lst) a[i + 1] = t;
		if(t == 0) break;
		lst = t;
	}
	set<int> s;
	for(int i = 0; i < n; i ++) s.insert(i);
	for(int i : a) if(i != -1) s.erase(i);
	vector<int> num;
	for(auto i = s.rbegin(); i != s.rend(); i ++) num.push_back(*i); 
	for(int l = 0, r = n - 1, id = 0; l <= r;) {
		if(a[l] > a[r]) {
			while(l + 1 <= r && a[l + 1] == -1) {
				l ++;
				a[l] = num[id ++];
			} 
			l ++;
		}
		else {
			while(l + 1 <= r && a[r - 1] == -1) {
				r --;
				a[r] = num[id ++];
			} 
			r --;
		}
	}
    return a;
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
