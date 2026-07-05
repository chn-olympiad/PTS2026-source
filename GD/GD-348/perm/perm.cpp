#include "perm.h"
using namespace std;
set<int> st;
int C;

void init(int c, int t) {
    C = c;
    return;
}

std::vector<int> perm(int n) {
	for (int i = 0; i <= n - 1; i++) {
		st.insert(i);
	}
	int L, R, l, r;
	if (C == 9 || C == 10) {
		L = R = 0;
	} else {
	    l = 0, r = n - 1;
	    while (l < r) {
	        int mid = (l + r) >> 1;
	        if (query(l, mid)) {
	            r = mid;
	        } else {
	            l = mid + 1;
	        }
	    }
		L = l, R = l;
	}
    vector<int> ans(n, -1);
    ans[L] = 0;
    st.erase(L);
    for (int i = 1; i <= n - 1; i++) {
    	int res = -1, res2 = -1, q = 0;
    	l = 0, r = L;
        while (l <= r) {
            int mid = (l + r) >> 1;
            q = query(mid, R);
            if (q > i) {
                l = mid + 1;
                res = mid;
            } else {
                r = mid - 1;
            }
        }
        if (~res) {
        	if (res == L) {
        		while (i < q) {
	        		auto pos = st.lower_bound(L);
					ans[*pos] = i;
					st.erase(pos);
					i++;
				}
				i--;
				continue;
			}
			ans[res] = i;
			st.erase(res);
			L = res;
			continue;
		}
        l = R, r = n - 1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (query(L, mid) == i) {
                l = mid + 1;
            } else {
                r = mid - 1;
                res2 = mid;
            }
    	}
    	ans[res2] = i;
		st.erase(res2);
		R = res2;
    }
    return ans;
}
