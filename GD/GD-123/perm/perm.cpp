#include "perm.h"
#include <iostream>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <stdlib.h>
#include <vector>
#include <map>
#define N 30005
//#define int long long
using namespace std;
int tr[N << 2];
#define ls(x) (x << 1)
#define rs(x) (x << 1 | 1)
void pushup(int x) {
	tr[x] = min(tr[ls(x)],tr[rs(x)]);
}
void build(int x,int l,int r) {
	tr[x] = 1e9 + 7;
	if (l == r) return;
	int mid = l + r >> 1;
	build(ls(x),l,mid),build(rs(x),mid + 1,r);
}
void update(int x,int l,int r,int pos,int val) {
	if (l == r) {
		tr[x] = val;
		return;
	}
	int mid = l + r >> 1;
	if (pos <= mid) update(ls(x),l,mid,pos,val);
	else update(rs(x),mid + 1,r,pos,val);
	pushup(x);
}
int Tquery(int x,int l,int r,int L,int R) {
	if (l > R || r < L) return 1e9 + 7;
	if (L <= l && r <= R) return tr[x];
	int mid = l + r >> 1,t1 = Tquery(ls(x),l,mid,L,R),t2 = Tquery(rs(x),mid + 1,r,L,R);
	return min(t1,t2);
}
int c,t;
void init(int cc, int tt) {
	c = cc,t = tt;
    return;
}
int L[N],R[N];
map<pair<int,int>,int> mp;
int mm;
int getquery(int l,int r) {
	if (l < 0 || r > mm - 1 || l > r) return cout << l << ' ' << r << '!',exit(0),-1;
//	return query(l,r);
	if (mp.count(make_pair(l,r))) return mp[{l,r}];
	return mp[{l,r}] = query(l,r);
}
vector<int> perm(int n) {
	mm = n;
	mp.clear();
    vector<int> p(n),ls;
    for (int i = 0;i < n;i ++) L[i] = R[i] = -1;
    int l = 0,r = n - 1,res = 0;
    while(l <= r) {
    	int mid = l + r >> 1;
    	if (getquery(l,mid) == 0) l = mid + 1;
    	else r = mid - 1,res = mid;
	}
//	cout << res;
	p[res] = 0;
	l = r = res;
	int zeros = res;
//    for (int num = 1;num < n;num ++) {
//    	bool flag = 1;
//    	int t1 = -1;
//    	if (l > 0) t1 = query(0,r),flag &= (t1 != num);
//    	printf("%d:\nQuery(%d,%d)=%d\n",num,0,r,t1);
//    	int t2 = -1;
//		if (r < n - 1) t2 = query(l,n - 1),flag &= (t2 != num);
//		printf("another: query(%d,%d)=%d\n",l,n - 1,t2);
//		if (flag) L[num] = l + 1,R[num] = r - 1,ls.push_back(num);//in the middle.
//    	else if (num != t1 && t1 != -1) {//left
//    		res = 0;
//    		int ll = 0,rr = l - 1;
//    		while(ll <= rr) {
//    			int mid = ll + rr >> 1;
//    			int t = query(mid,r);
//    			printf("query(%d,%d) = %d\n",mid,r,t);
//    			if (t > num) ll = mid + 1,res = mid;
//    			else rr = mid - 1;
//    			cout << res << endl;
//			}
//			p[res] = num;
////			l = res;
//			cout << "p" << res << '\n';
//		}
//		else if (t2 != -1 && num != t2){//right
////			res = n - 1;
////			cout << -1  << endl;
////			int ll = r + 1,rr = n - 1;
////			while(ll <= rr) {
////				int mid = ll + rr >> 1;
////				int t = query(l,mid);
////				printf("query(%d,%d)=%d\n",l,mid,t);
////				if (t > num) rr = mid - 1, res = mid;
////				else ll = mid + 1;
////				cout << ll << ' ' << rr << ' ' << res << endl;
////				cout << (ll <= rr) << endl;
////			}
////			cout << "w";
//////			res = 5;
//////			if (res == n) continue; 
////			p[res] = num;
////			cout << "q " << res << '\n';
////			r = res;
////			cout << l << ' ' << r << '\n';
//			res = n - 1;
//    		int ll = r + 1,rr = n - 1;
//    		while(ll <= rr) {
//    			int mid = ll + rr >> 1;
//    			int t = query(l,mid);
//    			printf("query(%d,%d) = %d\n",l,mid,t);
//    			if (t <= num) ll = mid + 1;
//    			else rr = mid - 1,res = mid;
//    			cout << res << endl;
//			}
//			p[res] = num;
////			r = max(r,res);
//			cout << "p" << res << '\n';
//		}
//		cout << num << ' ' << L[num] << ' ' << R[num] << ' ' << l << ' ' << r << '\n';
//		r = max(r,p[num]),l = min(l,p[num]);
//	}
	for (int num = 1;num < n;num ++) {
//		cout << num << ":\n";
//		cout << l << ' ' << r << '\n';
		int t1 = -1;
		if (l > 0) t1 = getquery(0,r);
		int t2 = -1;
		if (r < n - 1) t2 = getquery(l,n - 1);
//		cout << flag;
		if (getquery(l,r) > num) {
			L[num] = l + 1;
			R[num] = r - 1,ls.push_back(num);
			continue;
		}
		if (t1 != -1 && t1 != num) {
//			cout << "11\n";
			int ll = 0,rr = l - 1,ret = 0;
			while(ll <= rr) {
				int mid = ll + rr >> 1,tmp = getquery(mid,r);
				if (tmp > num) ret = mid,ll = mid + 1;
				else rr = mid - 1;
			}
			p[ret] = num;
			l = ret;
//			cout << ret << "p\n";
		}
		else if (t2 != -1 && t2 != num) {
//			cout << "22\n";
			int ll = r + 1,rr = n - 1,ret = rr;
			while(ll <= rr) {
				int mid = ll + rr >> 1,tmp = getquery(l,mid);
				if (tmp > num) rr = mid - 1,ret = mid;
				else ll = mid + 1;
			}
//			cout << ret << '\n';
			p[ret] = num;
			r = ret;
//			assert("ff");
		}
	}
	build(1,0,n - 1);
	for (int i = 0;i < n;i ++)
		if (!p[i] && zeros != i) update(1,0,n - 1,i,i);
	for (auto i : ls) {
		int pos = Tquery(1,0,n - 1,L[i],R[i]);
//		if (pos == 1e9 + 7) 
		p[pos] = i;
		update(1,0,n - 1,pos,1e9 + 7);
	}
//	for (int i = 0;i < n;i ++) cout << p[i] << ' ';
//	cout << endl;
    return p;
}
