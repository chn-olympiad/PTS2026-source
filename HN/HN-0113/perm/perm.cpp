#include<bits/stdc++.h>
#include "perm.h"

// #define DEBUG_OUTPUT

using namespace std;
using ll = long long;

const int MAXN = 1e5 + 15, MAXN_1to3 = 15;

int test_number;

void init(int c, int t) {
	test_number = c;
}

int lstans = -1;

map<pair<int, int>, int>query_ans;

int safe_query(int x, int y) {
	if(x > y)swap(x, y);
	lstans = (query_ans.count({x, y}) ? query_ans[{x, y}] : query_ans[{x, y}] = query(x, y));
#ifdef DEBUG_OUTPUT
	cout << "User query left: " << x << " right: " << y << " returnd ans:" << lstans << endl;
#endif
	return lstans;
}

struct Node{
	int l, r, x;
	bool operator < (const Node &oth) const {
		return x < oth.x;
	}
};

int q_ans[MAXN_1to3][MAXN_1to3];
bool pos[MAXN_1to3][MAXN_1to3];

vector<int> perm(int n) {
	vector<int> ans(n, -1);
	query_ans = {{{0, n - 1}, n}};
	if(test_number <= 3) {
		for(int l = 0; l < n; l++) {
			for(int p = 0; p < n; p++) {
				pos[l][p] = 1;
			}
		}
		for(int l = 0; l < n; l++) {
			for(int r = l; r < n; r++) {
				q_ans[l][r] = query(l, r);
				for(int g = 0; g < q_ans[l][r]; g++) {
					for(int i = 0; i < l; i++) {
						pos[g][i] = 0;
					}
					for(int i = r + 1; i < n; i++) {
						pos[g][i] = 0;
					}
				}
				for(int i = l; i <= r; i++) {
					pos[q_ans[l][r]][i] = 0;
				}
			}
		}
		for(int i = 0; i < n; i++) {
			for(int j = 0; j < n; j++) {
				if(pos[j][i]) {
					ans[i] = j;
					break;
				}
			}
			for(int k = 0; k < n; k++) {
				pos[ans[i]][k] = 0;
			}
		}
		return ans;
	}
	if(test_number == 9 || test_number == 10) {
		vector<bool> vis(n, 0);
		int mn = 1;
		ans[0] = 0;
#ifdef DEBUG_OUTPUT
		cout << "Query 1 successful." << endl;
#endif
			// return ans;
		for(int pos = 1, lst = 0; mn < n && pos < n;) {
#ifdef DEBUG_OUTPUT
		cout << "Now query: " << mn << endl;
#endif
			for(; safe_query(0, pos) <= mn && pos < n; pos++);
			
#ifdef DEBUG_OUTPUT
			cout << "R's change: " << lst << ' ' << pos << '\n';
#endif

			ans[pos] = mn;
			vis[mn] = 1;
			for(int s = mn + 1, i = lst; s < lstans && i < pos; s++) {
				for(; ~ans[i] && i < pos; i++);
				if(i >= pos)break;
				ans[i] = s;
				vis[s] = 1;
			}
			lst = pos;
			mn = lstans;
		}
		for(int i = 1, pos = 0; i < n && pos < n; i++) {
			if(vis[i])continue;
			for(; ~ans[pos]; pos++);
			ans[pos] = i;
		}
		return ans;
	}
	if(test_number == 11 || test_number == 12) {
		vector<bool> vis(n, 0);
		if(safe_query(0, 0)) {
			int mn = 1;
			ans[0] = 0;
	#ifdef DEBUG_OUTPUT
			cout << "Query 1 successful." << endl;
	#endif
				// return ans;
			for(int pos = 1, lst = 0; mn < n && pos < n;) {
	#ifdef DEBUG_OUTPUT
			cout << "Now query: " << mn << endl;
	#endif
				for(; safe_query(0, pos) <= mn && pos < n; pos++);
				
	#ifdef DEBUG_OUTPUT
				cout << "R's change: " << lst << ' ' << pos << '\n';
	#endif

				ans[pos] = mn;
				vis[mn] = 1;
				for(int s = mn + 1, i = lst; s < lstans && i < pos; s++) {
					for(; ~ans[i] && i < pos; i++);
					if(i >= pos)break;
					ans[i] = s;
					vis[s] = 1;
				}
				lst = pos;
				mn = lstans;
			}
			for(int i = 1, pos = 0; i < n && pos < n; i++) {
				if(vis[i])continue;
				for(; ~ans[pos]; pos++);
				ans[pos] = i;
			}
			return ans;
		} else {
			int mn = 1;
			ans[n - 1] = 0;
	#ifdef DEBUG_OUTPUT
			cout << "Query 1 successful." << endl;
	#endif
				// return ans;
			for(int pos = n - 2, lst = n - 1; mn < n && (~pos);) {
	#ifdef DEBUG_OUTPUT
			cout << "Now query: " << mn << endl;
	#endif
				for(; safe_query(pos, n - 1) <= mn && ~pos; pos--);
				
	#ifdef DEBUG_OUTPUT
				cout << "R's change: " << lst << ' ' << pos << '\n';
	#endif

				ans[pos] = mn;
				vis[mn] = 1;
				for(int s = mn + 1, i = lst - 1; s < lstans && i > pos; s++) {
					for(; ~ans[i] && i > pos; i--);
					if(i <= pos)break;
					ans[i] = s;
					vis[s] = 1;
				}
				lst = pos;
				mn = lstans;
			}
			for(int i = 1, pos = 0; i < n && pos < n; i++) {
				if(vis[i])continue;
				for(; ~ans[pos]; pos++);
				ans[pos] = i;
			}
			return ans;
		}
	}
	if(test_number <= 20) {
		vector<bool> vis(n, 0);
		int pos_0 = 0, pos_1 = 0, temp = 0;
		for(int L = 0, R = n - 1, mid; L <= R;) {
			mid = L + R >> 1;
			safe_query(0, mid) ? R = mid - 1, pos_0 = mid, temp = lstans : L = mid + 1;
		}
#ifdef DEBUG_OUTPUT
		cout << "Query 0 successful." << endl;
#endif
		int L, R;
		if(temp > 1) {
			for(int L = 0, R = pos_0 - 1, mid; L <= R;) {
				mid = L + R >> 1;
				safe_query(mid, pos_0) > 1 ? L = mid + 1, pos_1 = mid, temp = lstans : R = mid - 1;
			}
			L = pos_1, R = pos_0;
		} else {
			for(int L = pos_0 + 1, R = n - 1, mid; L <= R;) {
				mid = L + R >> 1;
				safe_query(pos_0, mid) > 1 ? R = mid - 1, pos_1 = mid, temp = lstans : L = mid + 1;
			}
			L = pos_0, R = pos_1;
		}
		ans[pos_0] = 0, ans[pos_1] = 1;
		for(int s = 2, pos = L; s < temp && pos <= R; s++) {
			for(; ~ans[pos] && pos <= R; pos++);
			if(pos > R)break;
			ans[pos] = s;
			vis[s] = 1;
		}
		int mn = temp;
#ifdef DEBUG_OUTPUT
		cout << "Query 1 successful." << endl;
#endif
			// return ans;
		for(; mn < n;) {
#ifdef DEBUG_OUTPUT
		cout << "Now query: " << mn << endl;
#endif
			int res = safe_query(0, R);
			if(res > mn) {
				int pos = -1, temp = 0;
				for(int l = 1, r = L, mid; l <= r;) {
					mid = l + r >> 1;
					safe_query(mid - 1, R) > mn ? l = mid + 1, pos = mid - 1, temp = lstans : r = mid - 1;
				}
#ifdef DEBUG_OUTPUT
				cout << "L's change: " << L << ' ' << pos << '\n';
#endif
				if(pos == -1) {
					mn++;
					continue;
				}
				L = pos;
				ans[L] = mn;
				// L--;
				vis[mn] = 1;
				for(int s = mn + 1, pos = L; s < temp && pos <= R; s++) {
					for(; ~ans[pos] && pos <= R; pos++);
					if(pos > R)break;
					ans[pos] = s;
					vis[s] = 1;
				}
				mn = temp;
			} else {
				int pos = n, temp = 0;
				for(int l = R, r = n - 2, mid; l <= r;) {
					mid = l + r >> 1;
					safe_query(L, mid + 1) > mn ? r = mid - 1, pos = mid + 1, temp = lstans : l = mid + 1;
				}
#ifdef DEBUG_OUTPUT
				cout << "R's change: " << R << ' ' << pos << '\n';
#endif
				if(pos == n) {
					mn++;
					continue;
				}
				R = pos;
				ans[R] = mn;
				// R++;
				vis[mn] = 1;
				for(int s = mn + 1, pos = L; s < temp && pos <= R; s++) {
					for(; ~ans[pos] && pos <= R; pos++);
					if(pos > R)break;
					ans[pos] = s;
					vis[s] = 1;
				}
				mn = temp;
			}
		}
		for(int i = 2, pos = 0; i < n && pos < n; i++) {
			if(vis[i])continue;
			for(; ~ans[pos]; pos++);
			if(pos >= n)break;
			ans[pos] = i;
		}
		return ans;
	}
}
