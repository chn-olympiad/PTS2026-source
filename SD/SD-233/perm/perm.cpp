#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int _id;
void init(int c, int t) {
	_id = c;
	return;
}
int ans[30005];
struct node{
	int val , l , r;
	bool friend operator < (const node &a , const node &b){
		return a.r - a.l < b.r - b.l;
	}
}a[30005];
namespace subB{
	inline vector <int> solve(int n){
		set <int> s;
		for (int i = 0;i < n;++i)s.insert(i);
		int l = 0 , r = n - 1 , lmex = n;
		while (l != r){
			if (query(l + 1 , r) == lmex - 1){
				a[lmex - 1].l = a[lmex - 1].r = l;
				l++;
			}else{
				a[lmex - 1].l = a[lmex - 1].r = r;
				r--;
			}
			lmex--;
		}
		a[0].l = a[0].r = l;
		sort (a , a + n);
		for (int i = 0;i < n;++i){
			auto it = s.lower_bound(a[i].l);
			assert(it != s.end());
			assert(*it <= a[i].r);
			ans[*it] = a[i].val;
			s.erase(it);
		}
		vector <int> v;
		for (int i = 0;i < n;++i){
			v.push_back(ans[i]);
			//printf ("%d " , ans[i]);
		}
		return v;
	}
}
vector<int> perm(int n) {
	set <int> s , ll , rr;
	for (int i = 0;i < n;++i){
		ans[i] = -1;
		a[i].val = i;
		a[i].l = a[i].r = -1;
		s.insert(i);
	}
	//if (_id == 11 || _id == 12)return subB::solve(n);
	int l = 0 , r = n - 1 , lmex = n , lst = 0 , pos = 0 , dir = 0;
	while (l != r){
		int ll = l , rr = r , vl = lmex , vr = lmex;
		if (dir){
			if (dir > 0){
				ll = pos;
				vl = lst;
			}
			if (dir < 0){
				rr = pos;
				vr = lst;
			}
		}
		lst = 0;
		pos = 0;
		dir = 0;
		while (ll < r && vl == lmex){
			ll++;
			vl = query(ll , r);
		}
		while (rr > l && vr == lmex){
			rr--;
			vr = query(l , rr);
		}
		if (vr == 0){
			//printf ("	!! %d %d\n" , vl , ll - 1);
			a[0].l = a[0].r = rr + 1;
			a[vl].l = a[vl].r = ll - 1;
			l = ll;
			lmex = vl;
			lst = 0;
			pos = rr;
			dir = -1;
			if (vl == 1)l = r = rr + 1;
		}else if (vl == 0){
			//printf ("	!! %d %d\n" , vr , rr + 1);
			a[0].l = a[0].r = ll - 1;
			a[vr].l = a[vr].r = rr + 1;
			r = rr;
			lmex = vr;
			lst = 0;
			pos = ll;
			dir = 1;
			if (vr == 1)l = r = ll - 1;
		}else if (vl > vr){
			//printf ("	! %d %d\n" , vl , ll - 1);
			a[vl].l = a[vl].r = ll - 1;
			l = ll;
			lmex = vl;
			lst = vr;
			pos = rr;
			dir = -1;
		}else{
			//printf ("	! %d %d\n" , vr , rr + 1);
			a[vr].l = a[vr].r = rr + 1;
			r = rr;
			lmex = vr;
			lst = vl;
			pos = ll;
			dir = 1;
		}
	}
	a[0].l = a[0].r = l;
	for (int i = 0;i < n;++i){
		if (a[i].l != -1){
			if (a[i].l >= a[0].l)rr.insert(a[i].val);
			if (a[i].l <= a[0].l)ll.insert(a[i].val);
		}
	}
	for (int i = 0;i < n;++i){
		if (a[i].l == -1){
			auto it = rr.lower_bound(a[i].val);
			it--;
			a[i].r = a[*it].l - 1;
			it = ll.lower_bound(a[i].val);
			it--;
			a[i].l = a[*it].r + 1;
		}
	}
	sort (a , a + n);
	for (int i = 0;i < n;++i){
		//printf ("%d %d %d\n" , a[i].val , a[i].l , a[i].r);
		auto it = s.lower_bound(a[i].l);
		assert(it != s.end());
		assert(*it <= a[i].r);
		ans[*it] = a[i].val;
		s.erase(it);
	}
	vector <int> v;
	for (int i = 0;i < n;++i){
		v.push_back(ans[i]);
		//printf ("%d " , ans[i]);
	}
	//puts("");
	return v;
}
/*
g++ grader.cpp perm.cpp -o a  -Wall -O2 -std=gnu++14

11 1
10
8 6 4 2 0 1 3 5 7 9

11 : 15

Good Luck!
*/
