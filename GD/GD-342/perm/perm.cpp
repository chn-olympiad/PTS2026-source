#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define mkp make_pair
typedef long long ll;
const ll N = 3E4+5;

int C, T;
//int mp[N][N];
//map<pair<int,int>,int> mp;
unordered_map<ll,int> mp;
bitset<N> vis;

void init(int c, int t) {
	C = c;
	T = t;
    return;
}

inline int ask(int x,int y){
//	if (mp.find(mkp(x,y)) != mp.end())	return mp[mkp(x,y)];
	if (mp.find(1LL*x*N+y) != mp.end())	return mp[1LL*x*N+y];	// 1
//	if (mp[x][y]^-1)	return mp[x][y];
//	return mp[mkp(x,y)] = query(x,y);
	return mp[1LL*x*N+y] = query(x,y);
//	return mp[x][y] = query(x,y);
//return 1;
}

vector<int> perm(int n) {
	mp.clear();
//	memset(mp,-1,sizeof(mp));
	vis &= 0;
	vector<int> vecans(n,-1);
//	cout << "begin" << "\n";
	int L = 0, R = n-1, mid, ans0, l, r;
	int _,tep;
	bool rq;
	int i,j,k;
	if (9 <= C && C <= 10){
		vecans[l = r = ans0 = 0] = 0, vis[0] = 1;
	}else{
		// find 0
		while (L < R){
			mid = (L+R) >> 1;
			_ = ask(L,mid);
			if (_){
				R = mid;
			}else{
				L = mid+1;
			}
		}
		vecans[l = r = ans0 = L] = 0, vis[0] = 1;
	}
	if (11 <= C && C <= 12){
		for(;r<n-1;r++){
//			if (r%1000 == 0)	cout << r << "\n";
			vecans[r+1] = _ = ask(0,r);
//			cout << r+1 << ' ' << _ << "\n";
//			vis[_] = 1;
			for(i=vecans[r]+1;i<_;i++){
				vecans[--l] = i;
			}
		}
		for(i=vecans[n-1]+1;l>0 && i < n;i++){
//			cout << i << "\n";
			vecans[--l] = i;
		}
//		for(auto i:vecans){
//			cout << i << ' ';
//		}
//		cout << "\n";
//		for(int i=0;i<n;i++){
//			if (!vis[i]){
//				vecans[--l] = i;
//			}
//		}
		return vecans;
	}
	for(i=1;i<n;i++){
		if (!vis[i]){
//			if (i%10000 == 0)	printf("%d\n",i);
//			cout << i << "\n";
			if (r == n-1){
				rq = 0;
			}else if (l == 0){
				rq = 1;
			}else{
				_ = ask(0,r);
				rq = (_ == i);
			}
			if (rq){
				L = r+1, R = n-1;
			}else{
				L = 0, R = l-1;
			}
//			cout << L << ' ' << R << " ";
			while (L < R){
				mid = (L+R) >> 1;
				if (rq){
					_ = ask(l,mid);
					if (_^i){
						R = mid;
					}else{
						L = mid+1;
					}
				}else{
					_ = ask(mid+1,r);
					if (_ == i){
						R = mid;
					}else{
						L = mid+1;
					}
				}
//				cout << L << "-" << R << "\n";
			}
//			cout << L << "\n";
			l = min(l,L);
			r = max(r,L);
//			cout << i << "\n";
			vis[i] = 1;
			vecans[L] = i;
//			cout << i << ' ' << rq << "\n";
			_ = ask(l,r);
			if (_^(i+1)){
				k = i+1;
				for(j=l;j<=r && k < _;j++){
					if (vecans[j] == -1){
						vis[k] = 1;
						vecans[j] = k++;
					}
				}
			}
//			if (rq){
//				if (r > n-2)	break;
//				_ =  ask(l,r);
//				tep = ask(l,r+1);
//				while (tep^_){
//					vis[_] = 1;
//					vecans[++r] = _;
//					_ = tep;
//					if (r > n-2)	break;
//					tep = ask(l,r+1);
////					cout << l << ' ' << r << '\n';
//				}
//			}else{
////				cout << i << ' ' << rq << "\n";
//				if (l < 1)	break;
//				_ = ask(l,r);
//				tep = ask(l-1,r);
//				while (tep^_){
//					vis[_] = 1;
//					vecans[--l] = _;
//					_ = tep;
//					if (l < 1)	break;
//					tep = ask(l-1,r);
//					
//				}
//			}
//			cout << l << '*' << r << "\n";
		}
	}
//	for(auto i:vecans){
//		cout << i << ' ';
//	}
//	cout << "\n";
//	cout << "end" << "\n";
    return vecans;
}
/*
g++ perm-test.cpp -o perm-test -std=gnu++14 -O2 -static
perm-test
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
perm


*/
