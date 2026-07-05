#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c, int t) {
	return;
}

std::vector<int> ans, pos;
int mex[15][15];

int MEX(int l, int r, int n, std::vector<int> w) {
    std::vector<int> s(n);
    for(int i = l; i <= r; i++) {
    	s[w[i]] = 1;
	}
    for (int i = 0; i < n; i++)
        if (!s[i])
            return i;
    return n;
}

bool vis[20];

void dfs(int x, int n, vector<int> a) {
	if(x == n) {
//		for(int i = 0; i < n; i++) cout << a[i] << ' ';
//		cout << endl;
		for(int i = 0; i < n; i++) {
			for(int j = i; j < n; j++) {
				if(MEX(i, j, n, a) != mex[i][j]) {
//					cout << i << ' ' << j << ' ' << MEX(i, j, n, a) << ' ' << mex[i][j] << endl;
					return;
				}
			}
		}
		ans = a;
		return;
	}
	for(int i = 0; i < n; i++) {
		if(vis[i]) continue;
//		cout << vis[i] << endl;
		vis[i] = 1;
		a[x] = i;
		dfs(x + 1, n, a);
		a[x] = 0;
		vis[i] = 0;
	}
}

std::vector<int> perm(int n) {
	ans.resize(n);
	pos.resize(3 * n);
	if(n <= 10) {
		for(int i = 0; i < n; i++) {
			for(int j = i; j < n; j++) {
				mex[i][j] = query(min(i, j), max(i, j));
			}
		}
		vector<int> a;
		a.resize(n);
		dfs(0, n, a);
		return ans;
	}
	int pos0 = 0, pos1 = 0;
	for(int i = 0; i < n; i++) {
		if(query(i, i) == 1) {
			pos0 = i;
			ans[i] = -1;
			break;
		}
	}
	for(int i = pos0 - 1; i >= 0; i--) {
		if(query(i, pos0) > 1) {
			ans[i] = 1; 
			pos1 = i;
			break;
		}
	}
	if(!pos1) {
		for(int i = pos0 + 1; i < n; i++) {
			if(query(pos0, i) > 1) {
				ans[i] = 1;
				pos1 = i;
				break;
			}
		}
	}
	int l = min(pos0, pos1), r = max(pos0, pos1);
	int lstl = l, lstr = r, val = 1;
	while(l != 0 || r != n - 1) {
		if(l - 1 >= 0) {
			l--;
			int x = query(l, r);
			if(x > val + 1) {
				ans[l] = ++val;
				lstl = l;
				int tmp = x - val - 1; 
				for(int i = l + 1; tmp; i++) {
					if(ans[i] == 0) {
						ans[i] = ++val;
						tmp--;
					}
				}
				int flag = 1;
				while(flag) {
					flag = 0;
					if(flag == 1) {
						for(int i = lstr + 1; i <= r; i++) {
							int x = query(l, i);
							if(x > val) {
								ans[i] = ++val;
								flag = 2;
								int tmp = x - val - 1; 
								for(int j = l + 1; tmp; j++) {
									if(ans[j] == 0) {
										ans[j] = ++val;
										tmp--;
									}
								}
							}
						}
					}
					else if(flag == 2) {
						for(int i = l; i <= lstl; i++) {
							int x = query(i, r);
							if(x > val) {
								ans[i] = ++val;
								flag = 1;
								int tmp = x - val - 1; 
								for(int j = i + 1; tmp; j++) {
									if(ans[j] == 0) {
										ans[j] = ++val;
										tmp--;
									}
								}
							}
						}
					}
				}
			}
		}
		if(r + 1 < n) {
			r++;
			int x = query(l, r);
			if(x > val + 1) {
				ans[r] = ++val;
				lstr = r;
				int tmp = x - val - 1; 
				for(int i = r - 1; tmp; i--) {
					if(ans[i] == 0) {
						ans[i] = ++val;
						tmp--;
					}
				}
				int flag = 2;
				while(flag) {
					flag = 0;
					if(flag == 1) {
						for(int i = lstr + 1; i <= r; i++) {
							int x = query(l, i);
							if(x > val) {
								ans[i] = ++val;
								flag = 2;
								int tmp = x - val - 1; 
								for(int j = l; tmp; j++) {
									if(ans[j] == 0) {
										ans[j] = ++val;
										tmp--;
									}
								}
							}
						}
					}
					else if(flag == 2) {
						for(int i = l; i <= lstl; i++) {
							int x = query(i, r);
							if(x > val) {
								ans[i] = ++val;
								flag = 1;
								int tmp = x - val - 1; 
								for(int j = i + 1; tmp; j++) {
									if(ans[j] == 0) {
										ans[j] = ++val;
										tmp--;
									}
								}
							}
						}
					}
				}
			}
		}
	}
	for(int i = 0; i < n; i++) {
		if(ans[i] == -1) ans[i] = 0;
	}
	return ans;
}
