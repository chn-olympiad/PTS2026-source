#include "perm.h"
#include<bits/stdc++.h>

using namespace std;

const int N = 3e4 + 5;

int sub, lst[N];

set <int> s;
stack <int> st;

void init(int c, int t) {
	sub = c;
}

std::vector<int> perm(int n) {
	vector <int> ans;
	ans.clear();
	s.clear();

	for(int i = 0; i < n; i ++) {
		ans.push_back(0);
		s.insert(i);
	}

	s.erase(0);
	
	// if(sub == 9 || sub == 10) {
	// 	lst[0] = 1;

	// 	for(int i = 1; i < n; i ++) {
	// 		int w = query(0, i);

	// 		if(w != lst[i - 1]) {
	// 			ans[i] = lst[i - 1];
	// 			s.erase(lst[i - 1]);
	// 		}
			
	// 		lst[i] = w;
	// 	}

	// 	for(int i = 1; i < n; i ++) {
	// 		if(!ans[i]) {
	// 			ans[i] = *s.begin();
	// 			s.erase(s.begin());
	// 		}
	// 	}

	// 	return ans;
	// }
	// else {
		for(int i = 0; i < n; i ++) {
			ans[i] = 1e9;
		}

		// int l = 0, r = n - 1;

		// while(l < r) {
		// 	int mid = (l + r >> 1);

		// 	if(query(l, mid)) {
		// 		r = mid;
		// 	}
		// 	else {
		// 		l = mid + 1;
		// 	}
		// }

		int lw = 0, rw = 0, l = 0, r = n - 1;
		lw = query(0, n - 2);
		rw = query(1, n - 1);
		ans[r] = lw;
		ans[l] = rw;

		for(int i = 1; i <= n - 2; i ++) {
			// cout << l << ' ' << r << ' ' << ans[l] << ' ' << ans[r] << '\n';

			if(ans[l] < ans[r]) {
				r --;
				int w = query(l, r - 1);

				if(w != lw) {
					ans[r] = w;
				}
				else {
					st.push(r);
				}

				lw = w;
			}
			else {
				l ++;
				int w = query(l + 1, r);

				if(w != rw) {
					ans[l] = w;
				}
				else {
					st.push(l);
				}

				rw = w;
			}
		}

		for(int i = 0; i <= n - 1; i ++) {
			if(ans[i] != 1e9) {
				s.erase(ans[i]);
			}
		}
		// swap(ans[1], ans[2]);

		while(st.size()) {
			ans[st.top()] = *s.begin();
			st.pop();
			s.erase(s.begin());
		}

		return ans;
	// }
}