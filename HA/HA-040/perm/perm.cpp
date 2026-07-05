#include <iostream>
#include <set>
#include <algorithm>
#include <vector>
#include "perm.h"

using namespace std;

int testId;

int query(int l, int r);

void init(int c, int t) {
	testId = c;
}

vector<int> perm(int n) {
	vector<int> ans(n);

	if(testId <= 3) {
		vector<vector<int>> table(n, vector<int>(n, 0));

		for(int l = 0; l <= n - 1; l++) {
			for(int r = l; r <= n - 1; r++) {
				table[l][r] = query(l, r);
			}
		}

		ans[0] = table[1][n - 1];
		ans[n - 1] = table[0][n - 2];

		vector<int> cand;

		for(int i = 0; i < n; i++) {
			if(i == ans[0] || i == ans[n - 1]) continue;
			cand.emplace_back(i);
		}

		do {
			vector<int> tans(n);
			for(int i = 1; i < n - 1; i++) {
				tans[i] = cand[i - 1];
			}
			tans[0] = ans[0];
			tans[n - 1] = ans[n - 1];

			int flag = true;

			for(int l = 0; l <= n - 1; l++) {
				if(!flag) {
					break;
				}
				for(int r = l; r <= n - 1; r++) {
					vector<int> cnt(n + 1, 0);

					for(int i = l; i <= r; i++) {
						cnt[tans[i]] = 1;
					}

					int mex = -1;

					for(int i = 0; i <= n; i++) {
						if(cnt[i] == 0) {
							mex = i;
							break;
						}
					}

					if(mex != table[l][r]) {
						flag = false;
						break;
					}
				}
			}

			if(flag) {
				ans = tans;
				break;
			}
		} while(next_permutation(cand.begin(), cand.end()));

		return ans;
	} else if(testId == 9 || testId == 10) {
		if(n == 2) {
			return {0, 1};
		}

		vector<int> pask(n - 1, 0);

		for(int i = 1; i < n - 1; i++) {
			pask[i] = query(0, i);
		}

		ans[n - 1] = pask[n - 2];
		ans[0] = 0;

		for(int i = n - 2; i >= 2; i--) {
			if(pask[i] > pask[i - 1]) {
				ans[i] = pask[i - 1];
			}
		}

		set<int> last;

		for(int i = 0; i < n; i++) {
			last.insert(i);
		}

		for(int i = 1; i < n; i++) {
			if(ans[i] != 0) {
				last.erase(ans[i]);
			}
		}

		last.erase(0);

		for(int i = 1; i < n; i++) {
			if(ans[i] == 0) {
				ans[i] = (*last.begin());
				last.erase(last.begin());
			}
		}

		return ans;
	} else {
		ans = vector<int>(n, -1);
		
		vector<int> pask(n - 1, 0), sask(n, 0);

		for(int i = 0; i < n - 1; i++) {
			pask[i] = query(0, i);
		}

		for(int i = 1; i < n; i++) {
			sask[i] = query(i, n - 1);
		}

		ans[0] = sask[1];
		ans[n - 1] = pask[n - 2];

		for(int i = n - 2; i >= 1; i--) {
			if(pask[i] > pask[i - 1]) {
				ans[i] = pask[i - 1];
			}
		}

		for(int i = 1; i < n - 1; i++) {
			if(sask[i] > sask[i + 1]) {
				ans[i] = sask[i + 1];
			}
		}

		set<int> last;

		for(int i = 0; i < n; i++) {
			last.insert(i);
		}

		for(int i = 0; i < n; i++) {
			if(ans[i] != -1) {
				last.erase(ans[i]);
			}
		}

		last.erase(0);

		for(int i = 0; i < n; i++) {
			if(ans[i] == -1) {
				ans[i] = (*last.begin());
				last.erase(last.begin());
			}
		}

		return ans;
	}
}
