// #include "perm.h"
// #include <bits/stdc++.h>
// using namespace std;
// void init(int c, int t) {
// }
// map<pair<int, int>, int> Q;

// inline int q(int l, int r) {
// 	if (Q.find(make_pair(l, r)) != Q.end())
// 		return Q[make_pair(l, r)];
// 	return Q[make_pair(l, r)] = query(l, r);
// }

// vector<int> perm(int n) {
// 	Q.clear();
// 	Q[make_pair(0, n - 1)] = n;
// 	vector<int> ans(n, -1);
// 	int l = 0, r = n - 1;
// 	while (l < r) {
// 		int mid = l + r >> 1;
// 		if (q(l, mid))
// 			r = mid;
// 		else
// 			l = mid + 1;
// 	}
// 	ans[l] = 0;
// 	// cerr << "Got 0 at " << l << '\n';
// 	for (int now = 1; now < n; now = q(l, r)) {
// 		if (q(0, r) > now) {  // now in [0,r]
// 			int nl = 0, nr = l - 1;
// 			while (nl < nr) {
// 				int mid = nl + nr >> 1;
// 				if (q(mid + 1, r) > now)
// 					nl = mid + 1;
// 				else
// 					nr = mid;
// 			}
// 			ans[nl] = now;
// 			l = nl;
// 			// cerr << "Got " << now << " at " << nl << '\n';
// 		} else {  // now in [l,n-1]
// 			int nl = r + 1, nr = n - 1;
// 			while (nl < nr) {
// 				int mid = nl + nr >> 1;
// 				if (q(l, mid) > now)
// 					nr = mid;
// 				else
// 					nl = mid + 1;
// 			}
// 			ans[nl] = now;
// 			r = nl;
// 			// cerr << "Got " << now << " at " << nl << '\n';
// 		}
// 		for (int i = now + 1, lim = q(l, r), p = l; i < lim; i++) {
// 			while (~ans[p] && p <= r)
// 				p++;
// 			ans[p] = i;
// 			// cerr << "Got " << i << " at " << p << '\n';
// 		}
// 	}
// 	return ans;
// }
#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
}
map<pair<int, int>, int> Q;

inline int q(int l, int r) {
	if (Q.find(make_pair(l, r)) != Q.end())
		return Q[make_pair(l, r)];
	return Q[make_pair(l, r)] = query(l, r);
}

vector<int> perm(int n) {
	Q.clear();
	Q[make_pair(0, n - 1)] = n;
	vector<int> ans(n, -1);
	int l = 0, r = n - 1;
	while (l < r) {
		int mid = l + r >> 1;
		if (q(l, mid))
			r = mid;
		else
			l = mid + 1;
	}
	ans[l] = 0;
	// cerr << "Got 0 at " << l << '\n';
	for (int now = 1; now < n; now = q(l, r)) {
		if (q(0, r) > now) {  // now in [0,r]
			for (int i = l - 1; ~i; i--) {
				if (q(i, r) > now) {
					ans[i] = now;
					l = i;
					break;
				}
			}
			// cerr << "Got " << now << " at " << nl << '\n';
		} else {  // now in [l,n-1]
			for (int i = r + 1; i < n; i++) {
				if (q(l, i) > now) {
					ans[i] = now;
					r = i;
					break;
				}
			}
			// cerr << "Got " << now << " at " << nl << '\n';
		}
		for (int i = now + 1, lim = q(l, r), p = l; i < lim; i++) {
			while (~ans[p] && p <= r)
				p++;
			ans[p] = i;
			// cerr << "Got " << i << " at " << p << '\n';
		}
	}
	return ans;
}
// #include <bits/stdc++.h>
// #include "perm.h"
// using namespace std;
// void init(int c, int t) {
// }
// map<pair<int, int>, int> Q;

// inline int q(int l, int r) {
// 	if (Q.find(make_pair(l, r)) != Q.end())
// 		return Q[make_pair(l, r)];
// 	// cerr << l << ' ' << r << '\n';
// 	return Q[make_pair(l, r)] = query(l, r);
// }

// vector<int> perm(int n) {
// 	Q.clear();
// 	Q[make_pair(0, n - 1)] = n;
// 	vector<int> ans(n, -1);
// 	int l = 0, r = n - 1, now = n;
// 	int L = q(l + 1, r), R = q(l, r - 1);
// 	vector<int> buf;
// 	while (l < r) {
// 		if (L == R) {  //????
// 			// cerr << "Got " << buf.back() << " at " << l << '\n';
// 			ans[l++] = buf.back();
// 			buf.pop_back();
// 			// cerr << "Got " << buf.back() << " at " << r << '\n';
// 			ans[r--] = buf.back();
// 			buf.pop_back();
// 		} else if (L < R) {	 // a[l]<a[r] --> pop r
// 			while (l < r && L < (R = q(l, r - 1))) {
// 				if (R == q(l, r)) {
// 					// cerr << "Got " << buf.back() << " at " << r << '\n';
// 					ans[r--] = buf.back();
// 					buf.pop_back();
// 				} else {
// 					// cerr << "Got " << R << " at " << r << '\n';
// 					ans[r--] = R;
// 					for (int i = R + 1; i < now; i++)
// 						buf.emplace_back(i);
// 					now = R;
// 				}
// 			}
// 		} else {  // a[l]>a[r] --> pop l
// 			while (l < r && (L = q(l + 1, r)) > R) {
// 				if (L == q(l, r)) {
// 					// cerr << "Got " << buf.back() << " at " << l << '\n';
// 					ans[l++] = buf.back();
// 					buf.pop_back();
// 				} else {
// 					// cerr << "Got " << L << " at " << l << '\n';
// 					ans[l++] = L;
// 					for (int i = L + 1; i < now; i++)
// 						buf.emplace_back(i);
// 					now = L;
// 				}
// 			}
// 		}
// 	}
// 	ans[l] = 0;
// 	// cerr << "Got 0 at " << l << '\n';
// 	return ans;
// }