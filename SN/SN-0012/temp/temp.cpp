#include <bits/stdc++.h>
#include "perm.h"
typedef long long ll;
using namespace std;
#define L(i,j,k) for(int i = (j);i <= (k);++i)
#define R(i,j,k) for(int i = (j);i >= (k);--i)
const int T = 3e4+10;
int op;
void init(int c, int t) {
	op = c;
    return;
}
//int query(int l,int r) {
//	
//}
int a[T];
map<pair<int,int>,int>fl;
int myquery(int l,int r) {
	if(fl.find(make_pair(l,r)) == fl.end()) {
//		cout << "? " << l << ' ' << r << '\n';
		int x = query(l,r);
		fl[make_pair(l,r)] = x;
		return x;
	}
	else {
		return fl[make_pair(l,r)];
	}
}
struct ttt {
	int s[T<<2];
	void up(int p) {
		s[p] = s[p<<1] + s[p<<1|1];
	}
	void build(int p,int l,int r) {
		if(l == r) {
			s[p] = 1;
			return ;
		}
		int mid = l+r>>1;
		build(p<<1,l,mid),build(p<<1|1,mid+1,r);
		up(p);
	}
	void ch(int p,int l,int r,int x) {
		if(l == r) {
			s[p] = 0;
			return ;
		}
		int mid = l+r>>1;
		if(x <= mid) ch(p<<1,l,mid,x);
		else ch(p<<1|1,mid+1,r,x);
		up(p);
	}
	int query(int p,int l,int r,int L) {
		if(l == r) {
			if(s[p] >= 1) return l;
			return l+1;
		}
		int mid = l+r>>1;
		if(L <= l) {
			if(s[p<<1] >= 1) return query(p<<1,l,mid,L);
			return query(p<<1|1,mid+1,r,L);
		}
		else if(L <= mid) {
			int x = query(p<<1,l,mid,L);
			if(L <= x && x <= mid) return x;
			return query(p<<1|1,mid+1,r,L);
		}
		else {
			return query(p<<1|1,mid+1,r,L);
		}
	}
}tree;
vector<int> perm(int n) {
	fl.clear();
	int c0 = n;
    if(9 <= op && op <= 10) c0 = 0;
    else {
    	for(int i = (1<<14);i;i >>= 1)
    		if(c0-i > n && myquery(c0-i,n-1) == 0)
    			c0 -= i;
    	c0--;
	}
	a[c0] = 0;
	tree.build(1,0,n-1);
	tree.ch(1,0,n-1,c0);
	int l = c0,r = c0,v = 1,lv;
	while(1) {
		if(v == n) break;
//		cout << "**" << l << ' ' << r << '\n';
		if(query(l,n-1) > v) {//have v
			while(1) {
				r++;
				lv = query(l,r);
				if(lv > v) {
					int xia;
					a[r] = v;
					tree.ch(1,0,n-1,r);
					L(i,v+1,lv-1) {
						xia = tree.query(1,0,n-1,l);
						tree.ch(1,0,n-1,xia);
						a[xia] = i;
					}
					v = lv;
					break;
				}
			}
		}
		else {
			while(1) {
				l--;
				lv = query(l,r);
				if(lv > v) {
					int xia;
					a[l] = v;
					tree.ch(1,0,n-1,l);
					L(i,v+1,lv-1) {
						xia = tree.query(1,0,n-1,l);
						tree.ch(1,0,n-1,xia);
						a[xia] = i;
					}
					v = lv;
					break;
				}
			}
		}
	}
	vector<int>vec;
	L(i,0,n-1) vec.push_back(a[i]);
	return vec;
}
//signed main() {
//	
//	return 0;
//}
